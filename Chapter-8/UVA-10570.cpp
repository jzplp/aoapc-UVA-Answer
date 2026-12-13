#include <stdio.h>
#include <string.h>
#define MAXN 505

int arr[MAXN];
int arr2[MAXN];
int mp[MAXN];
int n;
int resmin;

void swap(int i, int j)
{
  int a = arr2[i];
  arr2[i] = arr2[j];
  arr2[j] = a;
  mp[arr2[i]] = i;
  mp[arr2[j]] = j;
}

void setMp()
{
  int i, j, k;
  memset(mp, 0, sizeof(mp));
  for (i = 0; i < n; ++i)
  {
    mp[arr2[i]] = i;
  }
}

int computedCW()
{
  setMp();
  int i;
  int num = 0;
  for (i = 0; i < n; ++i)
  {
    if (arr2[i] == i + 1)
      continue;

    swap(i, mp[i + 1]);
    ++num;
  }
  return num;
}

int computedCCW()
{
  setMp();
  int i, j, k;
  int num = 0;
  for (i = n - 1; i >= 0; --i)
  {
    j = n - i;
    if (arr2[i] == j)
      continue;
    swap(i, mp[j]);
    ++num;
  }
  return num;
}

int main()
{
  int i, j;
  int res;
  while (scanf("%d", &n) > 0 && n > 0)
  {
    resmin = n;
    for (i = 0; i < n; ++i)
      scanf("%d", &arr[i]);
    for (i = 0; i < n; ++i)
    {
      for (j = 0; j < n; ++j)
        arr2[j] = arr[(j + i) % n];
      // 顺时针
      res = computedCW();
      if (resmin > res)
        resmin = res;
      for (j = 0; j < n; ++j)
        arr2[j] = arr[(j + i) % n];
      // 逆时针
      res = computedCCW();
      if (resmin > res)
        resmin = res;
    }
    printf("%d\n", resmin);
  }
  return 0;
}
