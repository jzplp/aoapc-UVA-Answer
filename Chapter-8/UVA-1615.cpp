#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#define MAXN 10005
#define MIND 1e-6

struct Village
{
  int x, y;
  double beg, end;
};

Village arrv[MAXN];
int l, d, n;

int doubleFlag(double left, double right)
{
  if (left > right)
    return 1;
  if (left < right)
    return -1;
  return 0;
}

int compare(const void *left, const void *right)
{
  double leftBeg = ((const Village *)left)->beg;
  double rightBeg = ((const Village *)right)->beg;
  // 相等
  if (abs(leftBeg - rightBeg) < MIND)
  {
    double leftEnd = ((const Village *)left)->end;
    double rightEnd = ((const Village *)right)->end;
    return doubleFlag(leftEnd, rightEnd);
  }
  return doubleFlag(leftBeg, rightBeg);
}

void setDis()
{
  double xlen;
  for (int i = 0; i < n; ++i)
  {
    xlen = sqrt(d * d - (arrv[i].y) * (arrv[i].y));
    arrv[i].beg = arrv[i].x - xlen;
    if (arrv[i].beg < 0)
      arrv[i].beg = 0;
    arrv[i].end = arrv[i].x + xlen;
    if (arrv[i].end > l)
      arrv[i].end = l;
  }
}

void printArrv()
{
  for (int i = 0; i < n; ++i)
    printf("%d %d %lf %lf\n", arrv[i].x, arrv[i].y, arrv[i].beg, arrv[i].end);
}

int computed()
{
  int num = 1;
  double step = arrv[0].end;
  for (int i = 1; i < n; ++i)
  {
    if (step > arrv[i].beg || arrv[i].beg - step < MIND)
      continue;
    ++num;
    step = arrv[i].end;
  }
  return num;
}

int main()
{
  int i;
  while (scanf("%d %d %d", &l, &d, &n) > 0 && l > 0)
  {
    for (i = 0; i < n; ++i)
      scanf("%d %d", &arrv[i].x, &arrv[i].y);
    setDis();
    qsort(arrv, n, sizeof(Village), compare);
    // printArrv();
    printf("%d\n", computed());
  }
  return 0;
}
