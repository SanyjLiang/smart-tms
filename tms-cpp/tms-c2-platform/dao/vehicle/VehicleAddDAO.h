#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/11/30

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/

#include "VehicleDAO.h"
#include <cstdint>
#include <limits>
#include <stdexcept>

class VehicleAddDAO final : public VehicleDAO
{
public:
    std::int64_t allocateId()
    {
        const auto id = sqlSession->executeQueryNumerical("SELECT UUID_SHORT()");
        if (id == 0 || id > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)()))
        {
            throw std::runtime_error("Could not allocate a vehicle or driver binding ID.");
        }
        return static_cast<std::int64_t>(id);
    }
};
