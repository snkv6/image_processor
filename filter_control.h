#pragma once

#include <memory>
#include <vector>
#include "parser.h"
#include "filters/parent.h"
#include "filters/crop.h"
#include "filters/greyscale.h"
#include "filters/negative.h"
#include "filters/sharpening.h"
#include "filters/edge_detection.h"
#include "filters/gaussian_blur.h"

std::vector<std::unique_ptr<ParentFilter>> GetFilterInstances(std::vector<FilterCommand>& commands);