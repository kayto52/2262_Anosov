#pragma once
#include <iostream>
#include "extbox.cpp"
#include "contents.cpp"

class package : public extbox, public contents {
public:
    package(double len, double wid, double hei, double thick, double p, double f)
        : extbox(len, wid, hei, thick), contents(p, f) {}

    double delivery_price() override {
        return contents::delivery_price() + box::volume() * 0.5;
    }
    void addr() override {
        extbox::addr();
        contents::addr();
    }
};
