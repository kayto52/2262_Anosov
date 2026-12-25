### Задача 1 – Оттепель
```python
n = int(input())
a = list(map(int, input().split()))

k = 0
ans = 0
for i in range(n):
    if a[i] > 0:
        k += 1
        if k > ans:
            ans = k
    else:
        k = 0

print(ans)
```

### Задача 2 – Тренировка памяти
```python
n, m = map(int, input().split())
a = list(range(1, n + 1))

for i in range(m):
    x, y = map(int, input().split())
    a[x - 1], a[y - 1] = a[y - 1], a[x - 1]

print(*a)
```

### Задача 3 – Матрица смежности
```python
n, m = map(int, input().split())
a = list(map(int, input().split()))

b = []
for i in range(n):
    b.append([0] * n)

for i in range(m - 1):
    x = a[i] - 1
    y = a[i + 1] - 1
    b[x][y] = 1
    b[y][x] = 1

for row in b:
    print(*row)
```

### Задача 4 – Переливание воды
```python
n = int(input())
v = list(map(int, input().split()))

m = min(v)
ans = 0

for i in range(n):
    if v[i] == m:
        break
    ans += v[i] - m

print(ans)
```

### Задача 5 – Еще одна задача про шоколадку
```python
def solve(n, m):
    if n == 1 or m == 1 or n % 2 == 0 or m % 2 == 0:
        return 1

    if n > m:
        n, m = m, n

    a = n * m // 2

    for i in range(n // 2 + 1, n):
        if a % i == 0 or (a + 1) % i == 0:
            return 2

    return 3

t = int(input())
for j in range(t):
    n, m = map(int, input().split())
    print(solve(n, m))
```
