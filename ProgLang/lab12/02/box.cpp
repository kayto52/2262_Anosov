class box {
private:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) : length(l), width(w), height(h) {}
    double volume();
    double surface();
};

double box::volume() {
    return length * width * height;
}

double box::surface() {
    return 2 * (length * width + length * height + width * height);
}
