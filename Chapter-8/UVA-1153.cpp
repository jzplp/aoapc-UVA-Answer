#include <stdio.h>
#include <stdlib.h>
#include <queue>
#define MAXN 800005

using namespace std;

struct Node
{
  int q, d;
};

Node arr[MAXN];
int n;

int compare(const void *left, const void *right)
{
  const Node *l = (const Node *)left;
  const Node *r = (const Node *)right;
  return l->d - r->d;
}

void printArr()
{
  for (int i = 0; i < n; ++i)
    printf("%d %d\n", arr[i].d, arr[i].q);
}

int computed()
{
  priority_queue<int> pq;
  int i, j, k;
  int time = 0;
  for (i = 0; i < n; ++i)
  {
    if (time + arr[i].q <= arr[i].d)
    {
      pq.push(arr[i].q);
      time += arr[i].q;
      continue;
    }
    if (pq.empty())
      continue;
    k = pq.top();
    if (arr[i].q < k && time - k + arr[i].q <= arr[i].d)
    {
      pq.pop();
      pq.push(arr[i].q);
      time = time - k + arr[i].q;
    }
  }
  return pq.size();
}

int main()
{
  int t, i, j;
  scanf("%d", &t);

  while (t--)
  {
    scanf("%d", &n);
    for (i = 0; i < n; ++i)
      scanf("%d %d", &arr[i].q, &arr[i].d);

    qsort(arr, n, sizeof(Node), compare);
    // printArr();
    printf("%d\n", computed());
    if (t != 0)
      putchar('\n');
  }

  return 0;
}