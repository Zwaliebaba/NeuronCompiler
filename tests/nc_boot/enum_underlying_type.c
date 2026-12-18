/* NC-Boot probe (R12): enumerations with a fixed underlying type. */
typedef unsigned char u8;

typedef enum NcBootKind : u8
{
  NcBootKindNone,
  NcBootKindSome,
} NcBootKind;

static_assert(sizeof(NcBootKind) == 1, "the underlying type sets the size");

int NcBootEnum(NcBootKind _kind)
{
  return _kind == NcBootKindSome;
}
