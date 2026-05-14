#pragma once

#include "parent.h"
#include <vector>
#include <cmath>

class GaussianBlur : public ParentFilter {
public:
    explicit GaussianBlur(double sigma);
    Image Apply(Image& image) const override;

private:
    double sigma_;
};