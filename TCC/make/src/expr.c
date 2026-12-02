/* expr.c - constant expressions of !if (MAKE.EXE code 1000:01BC-0AB9, data 15b4:0094).
 * Reconstructed from the binary; compiles with TCC 2.0 (tcc -c -mc -p -O -Z) to the same bytes. */

#include "make.h"


/* character classes (negative) and tokens (positive) */
#define C_BANG  (-20)
#define C_GT    (-19)
#define C_EQ    (-18)
#define C_LT    (-17)
#define C_QUOTE (-14)
#define C_ALPHA (-13)
#define C_AMP   (-12)
#define C_DIGIT (-11)
#define C_BAR   (-10)
#define C_SPACE (-9)
#define C_BAD   (-8)

#define T_END    0
#define T_ADD    1
#define T_SUB    2
#define T_MUL    3
#define T_DIV    4
#define T_MOD    5
#define T_AND    6
#define T_OR     7
#define T_XOR    8
#define T_SHL    9
#define T_SHR    10
#define T_QUEST  11
#define T_COLON  12
#define T_EQ     13
#define T_NE     14
#define T_LT     15
#define T_GT     16
#define T_LE     17
#define T_GE     18
#define T_ANDAND 19
#define T_OROR   20
#define T_NUMBER 21
#define T_NOT    22
#define T_COMPL  23
#define T_LPAREN 24
#define T_RPAREN 25

static int char_class[128] = {
	C_BAD, C_BAD, C_BAD, C_BAD, C_BAD, C_BAD, C_BAD, C_BAD,
	C_BAD, C_SPACE, C_SPACE, C_SPACE, C_SPACE, C_BAD, C_BAD, C_BAD,
	C_BAD, C_BAD, C_BAD, C_BAD, C_BAD, C_BAD, C_BAD, C_BAD,
	C_BAD, C_BAD, C_BAD, C_BAD, C_BAD, C_BAD, C_BAD, C_BAD,
	C_SPACE, C_BANG, C_BAD, C_BAD, C_BAD, T_MOD, C_AMP, C_QUOTE,
	T_LPAREN, T_RPAREN, T_MUL, T_ADD, C_BAD, T_SUB, C_BAD, T_DIV,
	C_DIGIT, C_DIGIT, C_DIGIT, C_DIGIT, C_DIGIT, C_DIGIT, C_DIGIT, C_DIGIT,
	C_DIGIT, C_DIGIT, T_COLON, C_BAD, C_LT, C_EQ, C_GT, T_QUEST,
	C_BAD, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA,
	C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA,
	C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA,
	C_ALPHA, C_ALPHA, C_ALPHA, C_BAD, C_BAD, C_BAD, T_XOR, C_ALPHA,
	C_BAD, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA,
	C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA,
	C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA, C_ALPHA,
	C_ALPHA, C_ALPHA, C_ALPHA, C_BAD, C_BAR, C_BAD, T_COMPL, C_BAD
};

/* binding power of each binary operator token, 0 = not an operator */
static char op_prec[21] = {
	0, 12, 12, 13, 13, 13, 8, 6, 7, 11, 11, 3, 3, 9, 9, 10, 10, 10, 10, 5, 4
};

/* associativity of each binding power: 1 = left, 2 = right */
static char prec_assoc[14] = {
	0, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};

/* _BSS order is TCC's identifier-hash order, not declaration order: these names give
 * val 0CC6, cur 0CCA, Lex 0CCE, err 0CD0, fval 0CD2, tval 0CD6 (the original names are unknown;
 * "Lex" is suggested by the debug strings). */
static long val;        /* value of a T_NUMBER token */
static char *cur;       /* scan position */
static int Lex;         /* current token */
static int err;         /* an error was reported */
static long tval;       /* left operand of the last ':' */
static long fval;       /* right operand of the last ':' */

static long near expr(int prec);
static long near term(void);
static int near lex(void);
static int near ident(void);
static int near number(void);
static int near charconst(void);
static int near escape(int quote);

int if_expression(char *s)
{
	long v;

	if (debug)
		print("#if buffer = %s\n", s);
	cur = s;
	v = expr(0);
	if (Lex > 0)
		error(if_syntax);
	if (Lex > 0 || err)
		return 0;
	return v != 0;
}

static long near term(void)
{
	long v;

	switch (Lex) {
	case T_SUB:
		lex();
		v = -term();
		break;
	case T_NOT:
		lex();
		v = !term();
		break;
	case T_COMPL:
		lex();
		v = ~term();
		break;
	case T_LPAREN:
		v = expr(0);
		if (err)
			break;
		if (Lex == T_RPAREN)    /* jz next; jmp bad: written as two gotos */
			goto next;
		goto bad;
	case T_NUMBER:
		v = val;
	next:
		lex();
		break;
	default:
	bad:
		error(if_syntax);
		err = 1;
		break;
	}
	if (debug)
		print("term = %ld Lex = %d\n", v, Lex);
	return v;
}

static long near expr(int prec)
{
	long x;
	long y;
	int assoc;
	int op;
	register int p;

	lex();
	if (err)
		return 0;
	x = term();
	if (err)
		return 0;
	assoc = prec_assoc[prec];
	for (;;) {
		if (debug)
			print("expr x = %ld Lex = %d\n", x, Lex);
		if (Lex > T_OROR)
			break;
		if (Lex <= 0)
			break;
		p = op_prec[Lex];
		op = Lex;
		if (p == 0)
			break;
		if (prec > p)
			break;
		if (prec == p && assoc == 1)
			break;
		y = expr(p);
		if (debug)
			print("expr y = %ld Lex = %d\n", y, Lex);
		if (err)
			return 0;
		switch (op) {
		case T_ADD:
			x += y;
			break;
		case T_SUB:
			x -= y;
			break;
		case T_MUL:
			x *= y;
			break;
		case T_AND:
			x = x & y;
			break;
		case T_OR:
			x = x | y;
			break;
		case T_XOR:
			x = x ^ y;
			break;
		case T_EQ:
			x = x == y;
			break;
		case T_NE:
			x = x != y;
			break;
		case T_GT:
			x = x > y;
			break;
		case T_LT:
			x = x < y;
			break;
		case T_GE:
			x = x >= y;
			break;
		case T_LE:
			x = x <= y;
			break;
		case T_SHL:
			x = x << y;
			break;
		case T_SHR:
			x = x >> y;
			break;
		case T_ANDAND:
			x = x && y;
			break;
		case T_OROR:
			x = x || y;
			break;
		case T_COLON:
			tval = x;
			fval = y;
			break;
		case T_QUEST:
			if (x)
				x = tval;
			else
				x = fval;
			break;
		case T_DIV:
			if (y == 0) {
				error(division_by_zero);
				err = 1;
			} else
				x = x / y;
			break;
		case T_MOD:
			if (y == 0) {
				error(division_by_zero);
				err = 1;
			} else
				x = x % y;
			break;
		}
	}
	return x;
}

static int near lex(void)
{
	register int c;
	int cls;

again:
	c = *cur++;
	if (c == 0)
		return Lex = T_END;
	cls = char_class[c];
	switch (cls) {
	default:
		return Lex = cls;
	case C_EQ:
		c = *cur++;
		if (c == '=')
			return Lex = T_EQ;
	case C_BAD:
		error(bad_const_char, c);
		err = 1;
		return Lex = -1;
	case C_BANG:
		c = *cur++;
		if (c == '=')
			return Lex = T_NE;
		cur--;
		return Lex = T_NOT;
	case C_ALPHA:
		return Lex = ident();
	case C_DIGIT:
		return Lex = number();
	case C_QUOTE:
		return Lex = charconst();
	case C_LT:
		c = *cur++;
		if (c == '<')
			return Lex = T_SHL;
		if (c == '=')
			return Lex = T_LE;
		cur--;
		return Lex = T_LT;
	case C_AMP:
		c = *cur++;
		if (c == '&')
			return Lex = T_ANDAND;
		cur--;
		return Lex = T_AND;
	case C_BAR:
		c = *cur++;
		if (c == '|')
			return Lex = T_OROR;
		cur--;
		return Lex = T_OR;
	case C_GT:
		c = *cur++;
		if (c == '>')
			return Lex = T_SHR;
		if (c == '=')
			return Lex = T_GE;
		cur--;
		return Lex = T_GT;
	case C_SPACE:
		goto again;
	}
}

static int near ident(void)
{
	char *p;

	for (p = cur; char_class[*p] == C_ALPHA || char_class[*p] == C_DIGIT; p++)
		;
	cur = p;
	val = 0;
	return T_NUMBER;
}

static int near number(void)
{
	int c;
	char *p;
	int base;

	cur--;
	if (*cur == '0') {
		cur++;
		if (*cur == 'x' || *cur == 'X') {
			cur++;
			base = 16;
		} else
			base = 8;
	} else
		base = 10;
	for (p = cur; *cur != 0; cur++) {
		c = tolower(*cur);
		if (char_class[*cur] == C_DIGIT)
			continue;
		if (base == 16 && c >= 'a' && c <= 'f') {
			*cur = c;
			continue;
		}
		if (c == 'l') {
			*cur = c;
			cur++;
		}
		break;
	}
	val = 0;
	for (; p < cur; p++) {
		if (*p == 'l')
			break;
		if (base == 8 && *p > '7') {
			error(bad_octal);
			err = 1;
			break;
		}
		if (*p >= 'a')
			*p += 10 - 'a';
		else
			*p -= '0';
		val = base * val + *p;
	}
	return T_NUMBER;
}

static int near charconst(void)
{
	int v;
	register int n;
	register int c;

	v = 0;
	for (n = 0; (c = escape('\'')) != -1; n++)
		if (n < 2)
			((char *)&v)[n] = c;
	if (n >= 2)
		error(char_const_too_long);
	val = v;
	return T_NUMBER;
}

static int near escape(int quote)
{
	register int c;
	int v;

	c = *cur++;
	if (c == -1 || c == quote)
		return -1;
	if (c == '\\') {
		c = *cur++;
		if (c == -1)
			return -1;
		switch (c) {
		case 't':
			return '\t';
		case 'n':
			return '\n';
		case 'b':
			return '\b';
		case 'r':
			return '\r';
		case 'f':
			return '\f';
		}
		if (c >= '0' && c <= '7') {
			v = c - '0';
			c = *cur++;
			if (c < '0' || c > '7')
				cur--;
			else {
				v = v * 8 + c - '0';
				c = *cur++;
				if (c < '0' || c > '7')
					cur--;
				else
					v = v * 8 + c - '0';
			}
			return v;
		}
	}
	return c;
}
