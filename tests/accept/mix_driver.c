unsigned Mix(unsigned _x, unsigned _y, unsigned _bias);

int main(void)
{
  return Mix(6u, 7u, 1u) != 43u || Mix(0xffffffffu, 2u, 3u) != 1u;
}
