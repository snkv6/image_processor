#pragma once

#include "parent.h"
#include "greyscale.h"

class EdgeDetection : public ParentFilter {
public:
    explicit EdgeDetection(double threshold);
    Image Apply(Image& image) const override;

private:
    const std::vector<std::vector<int>> matrix_ = {{0, -1, 0}, {-1, 4, -1}, {0, -1, 0}};
    double threshold_;
};