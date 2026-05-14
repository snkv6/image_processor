#pragma once

#include "../image.h"
#include <vector>

class ParentFilter {
public:
    virtual Image Apply(Image& image) const = 0;
    virtual ~ParentFilter() = default;
};
