/* float.h - compiler constant arithmetic on little-endian 80-bit values. */
#ifndef NC_FLOAT_H
#define NC_FLOAT_H

#include <stdint.h>

int FloatCompare(const char* _left, const char* _right);
void FloatAdd(char* _left, const char* _right);
void FloatSubtract(char* _left, const char* _right);
void FloatMultiply(char* _left, const char* _right);
void FloatDivide(char* _left, const char* _right);
void FloatFromInt(int32_t _value, char* _result);
void FloatFromUint(uint32_t _value, char* _result);
int32_t FloatToInt(const char* _value);
uint32_t FloatToUint(const char* _value);
void FloatToFloat(const void* _value, void* _result);
void FloatToDouble(const void* _value, void* _result);
void FloatRoundToFloat(char* _value);
void FloatRoundToDouble(char* _value);
void FloatParse(const char* _text, void* _result);

#endif
