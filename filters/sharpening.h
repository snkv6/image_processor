#pragma once

#include "parent.h"

class Sharpening : public ParentFilter {
public:
    Image Apply(Image& image) const override;

private:
    const std::vector<std::vector<int>> matrix_ = {{0, -1, 0}, {-1, 5, -1}, {0, -1, 0}};
};