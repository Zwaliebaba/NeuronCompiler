/* NC-Boot probe (informational): enumerations with a fixed underlying type. MSVC 19.52 rejects them (Q-35), so NC-Boot enums are plain. */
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
