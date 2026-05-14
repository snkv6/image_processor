#pragma once

#include "parent.h"

class Negative : public ParentFilter {
public:
    Negative() = default;
    Image Apply(Image& image) const override;
};