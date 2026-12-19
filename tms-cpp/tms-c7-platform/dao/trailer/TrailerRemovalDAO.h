#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/12/02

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

#include "BaseDAO.h"
#include <vector>

class TrailerRemovalDAO : public BaseDAO
{
public:
    bool lockTrailer(std::uint64_t enterpriseId, std::uint64_t bracketId);
    bool hasVehicleBinding(std::uint64_t bracketId);
    int markDeleted(std::uint64_t enterpriseId, std::uint64_t bracketId,
        std::uint64_t operatorId, const std::string& operatorName);
};
