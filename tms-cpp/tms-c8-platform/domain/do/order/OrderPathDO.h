#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: rei
 @Date: 2026/11/24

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

#include <cstdint>
#include <optional>
#include <string>

struct OrderPathDO
{
    uint64_t orderPathId;
    std::string orderId;
    int32_t type;
    std::string province;
    std::string provinceName;
    std::string city;
    std::string cityName;
    std::optional<std::string> district;
    std::optional<std::string> districtName;
    std::optional<std::string> address;
    std::optional<std::string> contactName;
    std::optional<std::string> contactPhone;
    std::optional<std::string> longitude;
    std::optional<std::string> latitude;
};
