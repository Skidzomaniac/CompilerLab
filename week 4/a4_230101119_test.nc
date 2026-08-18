static unsigned long int g0 = 0, g1[4] = { [0] = 1, [1] = 2, [2] = 3, [3] = 4 };
Bool flag = 1;
_Bool flag2 = 0;
char msg[] = "hello";
int ((wrapped));

int oldstyle(a, b);
int sum(int a, int b);
int varf(int first, ...);
void noop();

int oldstyle(a, b)
int a;
int b;
{
    return a + b;
}

int varf(int first, ...)
{
    return first;
}

void noop()
{
    return;
}

int sum(int a, int b)
{
    int i = 0, j = 1, arr[] = { [0] = 5, [1] = 6, [2] = 7 };
    int x = 1, y = 2;
    double d = 1.25e+2;
    char c = 'z';

    ;
    start: i = i + 1;

    if (i < 10)
        if (j < 5)
            j++;
        else
            j--;

    while (i < 5) {
        if (i == 2) {
            ++i;
            continue;
        }
        break;
    }

    do {
        --j;
    } while (j > 0);

    for (i = 0; i < 3; i = i + 1)
        j = j + i;

    for (int k = 0; k < 2; k = k + 1)
        j = j + k;

    case 1: j = j * 2;
    default: j = j / 2;

    j = arr[1];
    j = sum(i, j);
    j = oldstyle();

    j = (i < j) ? i : j;
    j = (i = 1, i + 2);

    j *= 2;
    j /= 2;
    j %= 2;
    j += 2;
    j -= 1;
    j <<= 1;
    j >>= 1;
    j &= 1;
    j ^= 1;
    j |= 1;

    i = +i;
    i = -i;
    i = ~i;
    i = !i;
    x = &j;
    y = *x;

    "string_literal_expression";

    return j;
}

int main()
{
    int p = 3;
    p = varf(p, 10, 20);
    noop();
    return sum(p, g1[2]);
}
