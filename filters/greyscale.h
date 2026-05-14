#pragma once

#include "parent.h"
#include <array>

const float REDCOEF = 0.299;
const float GREENCOEF = 0.587;
const float BLUECOEF = 0.114;

class Greyscale : public ParentFilter {
public:
    Greyscale() = default;
    Image Apply(Image& image) const override;
};