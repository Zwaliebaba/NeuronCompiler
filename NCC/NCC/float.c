/* float.c - host-independent arithmetic for the reconstruction's 80-bit constants. */
#include "float.h"

#include <string.h>

typedef struct FloatParts
{
  uint64_t significand;
  int exponent;
  bool negative;
} FloatParts;

typedef struct FloatWide
{
  uint64_t high;
  uint64_t low;
} FloatWide;

static FloatParts FloatLoad(const void* _value)
{
  const unsigned char* bytes = _value;
  FloatParts result = {};
  for (int i = 7; i >= 0; i--)
    result.significand = (result.significand << 8) | bytes[i];
  unsigned exponent = bytes[8] | ((unsigned)(bytes[9] & 0x7f) << 8);
  result.exponent = (int)(exponent ? exponent : 1) - 16383;
  result.negative = (bytes[9] & 0x80) != 0;
  if (exponent != 0x7fff && result.significand)
    while (!(result.significand >> 63))
    {
      result.significand <<= 1;
      result.exponent--;
    }
  return result;
}

static FloatWide FloatShiftRight(FloatWide _value, unsigned _count)
{
  if (!_count)
    return _value;
  bool sticky;
  if (_count < 64)
  {
    sticky = (_value.low << (64 - _count)) != 0;
    _value.low = (_value.high << (64 - _count)) | (_value.low >> _count);
    _value.high >>= _count;
  }
  else if (_count == 64)
  {
    sticky = _value.low != 0;
    _value.low = _value.high;
    _value.high = 0;
  }
  else if (_count < 128)
  {
    sticky = _value.low != 0 || (_value.high << (128 - _count)) != 0;
    _value.low = _value.high >> (_count - 64);
    _value.high = 0;
  }
  else
  {
    sticky = _value.high != 0 || _value.low != 0;
    _value.high = _value.low = 0;
  }
  _value.low |= (uint64_t)sticky;
  return _value;
}

static void FloatStore(void* _result, FloatWide _value, int _exponent, bool _negative)
{
  unsigned exponent = 0;
  if (_value.high || _value.low)
  {
    while (!(_value.high >> 63))
    {
      _value.high = (_value.high << 1) | (_value.low >> 63);
      _value.low <<= 1;
      _exponent--;
    }
    if (_exponent < -16382)
    {
      _value = FloatShiftRight(_value, (unsigned)(-16382 - _exponent));
      _exponent = -16382;
    }
    uint64_t half = UINT64_C(1) << 63;
    if (_value.low > half || (_value.low == half && (_value.high & 1)))
      if (++_value.high == 0)
      {
        _value.high = half;
        _exponent++;
      }
    if (_exponent > 16383)
    {
      _value.high = half;
      exponent = 0x7fff;
    }
    else if (_value.high >> 63)
      exponent = (unsigned)(_exponent + 16383);
  }
  unsigned char* bytes = _result;
  for (unsigned i = 0; i < 8; i++)
    bytes[i] = (unsigned char)(_value.high >> (8 * i));
  bytes[8] = (unsigned char)exponent;
  bytes[9] = (unsigned char)((exponent >> 8) | (_negative ? 0x80 : 0));
}

static void FloatSpecial(void* _result, bool _negative, bool _nan)
{
  FloatStore(_result, (FloatWide){UINT64_C(1) << 63, 0}, 16384, _negative);
  if (_nan)
    ((unsigned char*)_result)[7] |= 0x40;
}

int FloatCompare(const char* _left, const char* _right)
{
  FloatParts left = FloatLoad(_left);
  FloatParts right = FloatLoad(_right);
  if (!left.significand && !right.significand)
    return 0;
  if (left.negative != right.negative)
    return left.negative ? -1 : 1;
  int result;
  if (!left.significand || !right.significand)
    result = left.significand ? 1 : -1;
  else if (left.exponent != right.exponent)
    result = left.exponent > right.exponent ? 1 : -1;
  else
    result = (left.significand > right.significand) - (left.significand < right.significand);
  return left.negative ? -result : result;
}

void FloatAdd(char* _left, const char* _right)
{
  FloatParts left = FloatLoad(_left);
  FloatParts right = FloatLoad(_right);
  if (left.exponent == 16384 || right.exponent == 16384)
  {
    bool nan = (left.exponent == 16384 && left.significand != (UINT64_C(1) << 63)) ||
               (right.exponent == 16384 && right.significand != (UINT64_C(1) << 63)) ||
               (left.exponent == right.exponent && left.negative != right.negative);
    FloatSpecial(_left, left.exponent == 16384 ? left.negative : right.negative, nan);
    return;
  }
  if (!left.significand)
  {
    memcpy(_left, _right, 10);
    return;
  }
  if (!right.significand)
    return;
  if (left.exponent < right.exponent || (left.exponent == right.exponent && left.significand < right.significand))
  {
    FloatParts temporary = left;
    left = right;
    right = temporary;
  }
  FloatWide small = FloatShiftRight((FloatWide){right.significand, 0}, (unsigned)(left.exponent - right.exponent));
  FloatWide result;
  if (left.negative == right.negative)
  {
    result = (FloatWide){left.significand + small.high, small.low};
    if (result.high < left.significand)
    {
      result = FloatShiftRight(result, 1);
      result.high |= UINT64_C(1) << 63;
      left.exponent++;
    }
  }
  else
    result = (FloatWide){left.significand - small.high - (small.low != 0), 0 - small.low};
  FloatStore(_left, result, left.exponent, (result.high || result.low) && left.negative);
}

void FloatSubtract(char* _left, const char* _right)
{
  char opposite[10];
  memcpy(opposite, _right, sizeof opposite);
  opposite[9] ^= (char)0x80;
  FloatAdd(_left, opposite);
}

void FloatMultiply(char* _left, const char* _right)
{
  FloatParts left = FloatLoad(_left);
  FloatParts right = FloatLoad(_right);
  bool negative = left.negative != right.negative;
  if (left.exponent == 16384 || right.exponent == 16384)
  {
    FloatSpecial(_left, negative, !left.significand || !right.significand ||
                 (left.exponent == 16384 && left.significand != (UINT64_C(1) << 63)) ||
                 (right.exponent == 16384 && right.significand != (UINT64_C(1) << 63)));
    return;
  }
  uint64_t low = (uint64_t)(uint32_t)left.significand * (uint32_t)right.significand;
  uint64_t cross1 = (left.significand >> 32) * (uint32_t)right.significand;
  uint64_t cross2 = (uint64_t)(uint32_t)left.significand * (right.significand >> 32);
  uint64_t middle = (low >> 32) + (uint32_t)cross1 + (uint32_t)cross2;
  FloatWide product = {(left.significand >> 32) * (right.significand >> 32) + (cross1 >> 32) + (cross2 >> 32) + (middle >> 32),
                       (middle << 32) | (uint32_t)low};
  FloatStore(_left, product, left.exponent + right.exponent + 1, negative);
}

void FloatDivide(char* _left, const char* _right)
{
  FloatParts left = FloatLoad(_left);
  FloatParts right = FloatLoad(_right);
  bool negative = left.negative != right.negative;
  if (!right.significand || left.exponent == 16384 || right.exponent == 16384)
  {
    if (right.exponent == 16384 && left.exponent != 16384)
      FloatStore(_left, (FloatWide){}, 0, negative);
    else
      FloatSpecial(_left, negative, !left.significand || left.exponent == right.exponent ||
                   (left.exponent == 16384 && left.significand != (UINT64_C(1) << 63)));
    return;
  }
  if (!left.significand)
  {
    FloatStore(_left, (FloatWide){}, 0, negative);
    return;
  }
  int exponent = left.exponent - right.exponent;
  uint64_t remainder = left.significand;
  if (remainder < right.significand)
  {
    remainder <<= 1;
    exponent--;
  }
  remainder -= right.significand;
  FloatWide quotient = {UINT64_C(1) << 63, 0};
  for (int bit = 126; bit >= 0; bit--)
  {
    bool carry = (remainder >> 63) != 0;
    remainder <<= 1;
    if (carry || remainder >= right.significand)
    {
      remainder -= right.significand;
      if (bit >= 64)
        quotient.high |= UINT64_C(1) << (bit - 64);
      else
        quotient.low |= UINT64_C(1) << bit;
    }
  }
  quotient.low |= (uint64_t)(remainder != 0);
  FloatStore(_left, quotient, exponent, negative);
}

void FloatFromUint(uint32_t _value, char* _result)
{
  FloatStore(_result, (FloatWide){_value, 0}, 63, false);
}

void FloatFromInt(int32_t _value, char* _result)
{
  uint32_t magnitude = _value < 0 ? 0 - (uint32_t)_value : (uint32_t)_value;
  FloatStore(_result, (FloatWide){magnitude, 0}, 63, _value < 0);
}

uint32_t FloatToUint(const char* _value)
{
  FloatParts parts = FloatLoad(_value);
  if (!parts.significand || parts.exponent < 0 || parts.exponent > 63)
    return 0;
  uint32_t result = (uint32_t)(parts.significand >> (63 - parts.exponent));
  return parts.negative ? 0 - result : result;
}

int32_t FloatToInt(const char* _value)
{
  return (int32_t)FloatToUint(_value);
}

static uint64_t FloatIeeeBits(const void* _value, int _precision, int _minExponent, int _maxExponent)
{
  FloatParts parts = FloatLoad(_value);
  uint64_t fractionBit = UINT64_C(1) << (_precision - 1);
  uint64_t sign = (uint64_t)parts.negative << (_precision == 24 ? 31 : 63);
  uint64_t infinity = (uint64_t)(_maxExponent * 2 + 1) << (_precision - 1);
  if (parts.exponent == 16384)
    return sign | infinity | (parts.significand != (UINT64_C(1) << 63) ? fractionBit >> 1 : 0);
  if (!parts.significand)
    return sign;
  unsigned shift = (unsigned)(64 - _precision);
  if (parts.exponent < _minExponent)
    shift += (unsigned)(_minExponent - parts.exponent);
  uint64_t significand = 0;
  if (shift < 64)
  {
    uint64_t half = UINT64_C(1) << (shift - 1);
    uint64_t remainder = parts.significand & ((UINT64_C(1) << shift) - 1);
    significand = (parts.significand >> shift) + (uint64_t)(remainder > half || (remainder == half && ((parts.significand >> shift) & 1)));
  }
  else if (shift == 64)
    significand = parts.significand > (UINT64_C(1) << 63);
  if (parts.exponent < _minExponent)
    return sign | significand;
  if (significand == fractionBit * 2)
  {
    significand >>= 1;
    parts.exponent++;
  }
  if (parts.exponent > _maxExponent)
    return sign | infinity;
  return sign | ((uint64_t)(parts.exponent + _maxExponent) << (_precision - 1)) | (significand & (fractionBit - 1));
}

void FloatToFloat(const void* _value, void* _result)
{
  uint32_t bits = (uint32_t)FloatIeeeBits(_value, 24, -126, 127);
  memcpy(_result, &bits, sizeof bits);
}

void FloatToDouble(const void* _value, void* _result)
{
  uint64_t bits = FloatIeeeBits(_value, 53, -1022, 1023);
  memcpy(_result, &bits, sizeof bits);
}

static void FloatRound(char* _value, int _precision, int _minExponent, int _maxExponent)
{
  uint64_t bits = FloatIeeeBits(_value, _precision, _minExponent, _maxExponent);
  uint64_t fractionBit = UINT64_C(1) << (_precision - 1);
  unsigned exponent = (unsigned)((bits >> (_precision - 1)) & (unsigned)(_maxExponent * 2 + 1));
  bool negative = (bits >> (_precision == 24 ? 31 : 63)) != 0;
  if (exponent == (unsigned)(_maxExponent * 2 + 1))
    FloatSpecial(_value, negative, (bits & (fractionBit - 1)) != 0);
  else
    FloatStore(_value, (FloatWide){((bits & (fractionBit - 1)) | (exponent ? fractionBit : 0)) << (64 - _precision), 0},
               exponent ? (int)exponent - _maxExponent : _minExponent, negative);
}

void FloatRoundToFloat(char* _value)
{
  FloatRound(_value, 24, -126, 127);
}

void FloatRoundToDouble(char* _value)
{
  FloatRound(_value, 53, -1022, 1023);
}

void FloatParse(const char* _text, void* _result)
{
  char value[10] = {};
  char ten[10];
  char digit[10];
  FloatFromUint(10, ten);
  bool negative = *_text == '-';
  if (*_text == '+' || *_text == '-')
    _text++;
  int fractional = 0;
  bool point = false;
  while ((*_text >= '0' && *_text <= '9') || *_text == '.')
  {
    if (*_text == '.')
      point = true;
    else
    {
      FloatMultiply(value, ten);
      FloatFromUint((uint32_t)(*_text - '0'), digit);
      FloatAdd(value, digit);
      fractional += point;
    }
    _text++;
  }
  int exponent = 0;
  if (*_text == 'e' || *_text == 'E')
  {
    _text++;
    bool exponentNegative = *_text == '-';
    if (*_text == '+' || *_text == '-')
      _text++;
    while (*_text >= '0' && *_text <= '9')
    {
      if (exponent < 100000)
        exponent = exponent * 10 + (*_text - '0');
      _text++;
    }
    if (exponentNegative)
      exponent = -exponent;
  }
  exponent -= fractional;
  bool divide = exponent < 0;
  unsigned power = (unsigned)(divide ? -exponent : exponent);
  while (power)
  {
    if (power & 1)
    {
      if (divide)
        FloatDivide(value, ten);
      else
        FloatMultiply(value, ten);
    }
    power >>= 1;
    if (power)
      FloatMultiply(ten, ten);
  }
  if (negative)
    value[9] ^= (char)0x80;
  memcpy(_result, value, sizeof value);
}
