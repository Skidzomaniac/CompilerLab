/* Multi-line comment test
   spanning multiple lines */

// Single-line comment test

// === Keywords ===
int main_func(void) {
    break;
    default:
    return 0;
    case 1:
    float f;
    short s;
    double d;
    char c;
    for (;;) {}
    signed int si;
    while (1) {}
    else {}
    unsigned long ul;
    _Bool flag;
    continue;
    if (1) {}
    static int st;
    do {} while(0);
}

// === Identifiers ===
int myVariable;
float _underscore;
char abcXYZ123;
int A;
double longIdentifierName;

// === Integer Constants ===
int a = 0;
int b = 1;
int c = 42;
int d = 9999;
int e = 1234567890;

// === Floating Constants ===
float f1 = 3.14;
float f2 = .5;
float f3 = 100.;
float f4 = 0.001;
double f5 = 123.456;

// === Character Constants ===
char ch1 = 'a';
char ch2 = 'Z';
char ch3 = '0';
char ch4 = '\n';
char ch5 = '\t';
char ch6 = '\\';
char ch7 = '\'';
char ch8 = '\a';
char ch9 = '\b';
char ch10 = '\f';
char ch11 = '\r';
char ch12 = '\v';
char ch13 = '\?';
char ch14 = '\"';

// === String Literals ===
char *s1 = "hello world";
char *s2 = "";
char *s3 = "with\nnewline";
char *s4 = "tab\there";
char *s5 = "escaped\\backslash";
char *s6 = "quote\"inside";
char *s7 = "mixed\t\n\\chars";

// === All Punctuators ===
// Brackets
int arr[10];
arr[0] = (int)(arr[1]);
{ }

// Member access via arrow and dot
int dot_test;
int *ptr;
ptr->field;

// Increment / decrement
int x = 0;
x++;
x--;
++x;
--x;

// Unary operators
int y = ~x;
int z = !x;
int w = -x;
int u = +x;
int ptr_val = *(&x);

// Arithmetic binary
int r1 = x + y;
int r2 = x - y;
int r3 = x * y;
int r4 = x / y;
int r5 = x % y;

// Shift
int r6 = x << 2;
int r7 = x >> 1;

// Relational
int r8  = x < y;
int r9  = x > y;
int r10 = x <= y;
int r11 = x >= y;
int r12 = x == y;
int r13 = x != y;

// Bitwise binary
int r14 = x & y;
int r15 = x ^ y;
int r16 = x | y;

// Logical binary
int r17 = x && y;
int r18 = x || y;

// Ternary
int r19 = x ? y : z;

// Semicolon and comma
int a1, b1, c1;
a1 = 1; b1 = 2; c1 = 3;

// Compound assignment
x = 5;
x += 1;
x -= 1;
x *= 2;
x /= 2;
x %= 3;
x <<= 1;
x >>= 1;
x &= 255;
x ^= 15;
x |= 240;

// Ellipsis punctuator
void varfunc(int n, ...);

// Nested and complex expressions
int complex_expr = ((a1 + b1) * c1 - (x >> 1)) % 7;
_Bool bool_expr = (x >= 0) && (y <= 100) || !flag;

// === Error cases (uncomment to test error reporting) ===
// int bad = @;
// char bad_char = 'unterminated
// char *bad_str = "unterminated
