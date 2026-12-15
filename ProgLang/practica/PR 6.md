### Задача 1 – Мост глупости
```python
n = int(input())
a = list(map(int, input().split()))

k = 0
for i in range(n):
    if a[i] >= 270:
        k = i + 1
        break

if k == 0:
    print("No crash")
else:
    print("Crash", k)
```

### Задача 2 – Желание
```python
n = int(input())
a = []
for i in range(n):
    a.append(input())

ans = []
for i in range(1, n - 1):
    if a[i - 1] == a[i + 1]:
        ans.append(i + 1)

if len(ans) == 0:
    print(-1)
else:
    print(*ans)
```

### Задача 3 – Число максимумов
```python
n = int(input())
a = list(map(int, input().split()))

m = a[0]
cnt = 0
ans = []

for x in a:
    if x > m:
        m = x
        cnt = 1
    elif x == m:
        cnt += 1
    ans.append(m)
    ans.append(cnt)

print(*ans)
```

### Задача 4 – Бюрократия
```python
n = int(input())
a = list(map(int, input().split()))

path = []
cur = 1

while cur != 0:
    path.append(cur)
    cur = a[cur - 1]

for i in range(len(path) - 2, -1, -1):
    path.append(path[i])

print(*path)
```

### Задача 5 – Пешки
```python
board = []
for i in range(8):
    board.append(input())

white = 0
black = 0

for r in range(8):
    for c in range(8):
        if board[r][c] == "w":
            if board[r - 1][c] == ".":
                white += 1
                if r == 6 and board[r - 2][c] == ".":
                    white += 1
            if c > 0 and board[r - 1][c - 1] == "b":
                white += 1
            if c < 7 and board[r - 1][c + 1] == "b":
                white += 1
        elif board[r][c] == "b":
            if board[r + 1][c] == ".":
                black += 1
                if r == 1 and board[r + 2][c] == ".":
                    black += 1
            if c > 0 and board[r + 1][c - 1] == "w":
                black += 1
            if c < 7 and board[r + 1][c + 1] == "w":
                black += 1

print(white, black)
```
