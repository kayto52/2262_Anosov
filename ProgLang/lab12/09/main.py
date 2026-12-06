class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y
    def __str__(self):
        return f"({self.x}, {self.y})"

class Rectangle:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2
    def __str__(self):
        return f"Rectangle: {self.p1} - {self.p2}"

def area(self):
    return abs(self.p2.x - self.p1.x) * abs(self.p1.y - self.p2.y)

r = Rectangle(Point(1, 5), Point(6, 2))
Rectangle.area = area
print(r)
print("Area =", r.area())
