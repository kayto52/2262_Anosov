from math import sqrt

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

class Segment:
    def __init__(self, p1, p2):
        self.p1 = p1
        self.p2 = p2
    def __str__(self):
        return f"Segment: {self.p1} - {self.p2}"
    def length(self):
        dx = self.p2.x - self.p1.x
        dy = self.p2.y - self.p1.y
        return sqrt(dx * dx + dy * dy)

obj = Rectangle(Point(1, 5), Point(4, 1))
print(obj)

obj.__class__ = Segment
print(obj, obj.length())
