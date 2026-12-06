class Point:
    count = 0
    def __init__(self, x, y):
        Point.count += 1
        self.num = Point.count
        self.x = x
        self.y = y
    def __str__(self):
        return 'P' + str(self.num) + '(' + str(self.x) + ',' + str(self.y) + ')'


a = Point(10, 0)
b = Point(-5, 5)
c = Point(0, 10)
print(a, b, c)
print(a.__dict__, a.__class__)
print(Point.__dict__)
print(Point.__class__)
