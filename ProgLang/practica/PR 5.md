### Задача 1 – Усреднение последовательности
```python
n, m = map(int, input().split())
a = list(map(float, input().split()))

for step in range(m):
    b = []
    b.append((2 * a[0] + a[1]) / 3)
    for i in range(1, n - 1):
        b.append((a[i - 1] + a[i] + a[i + 1]) / 3)
    b.append((2 * a[n - 1] + a[n - 2]) / 3)
    a = b

print(*a)
```

### Задача 2 – Сортировка по абсолютному значению
```python
n = int(input())
a = list(map(int, input().split()))

a.sort(key=lambda x: (abs(x), x))

print(*a)
```

### Задача 3 – Гербафрика
```python
s = input()
n = int(input())

d = {}
for i in range(n):
    k = input()
    v = input()
    d[k] = v

for i in range(1, len(s)):
    w1 = s[:i]
    w2 = s[i:]
    if w1 in d and w2 in d:
        print(d[w1] + d[w2])
        break
```

### Задача 4 – Транспонирование матрицы
```python
n, m = map(int, input().split())

a = []
for i in range(n):
    row = list(map(int, input().split()))
    a.append(row)

for j in range(m):
    for i in range(n):
        print(a[i][j])
```
