/* NC-Boot probe (R12): the C23 empty initializer `{}`. */
typedef struct NcBootPair
{
  int first;
  int second;
} NcBootPair;

int NcBootEmptyInit(void)
{
  NcBootPair pair = {};
  int values[4] = {};
  return pair.first + pair.second + values[3];
}
