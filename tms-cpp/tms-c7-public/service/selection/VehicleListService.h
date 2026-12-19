#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may obtain a copy of the License at https://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
*/
#include "domain/query/selection/VehicleListQuery.h"
#include "domain/dto/selection/VehicleListDTO.h"
#include <cstdint>
class VehicleListService
{
public:
    VehiclePageDTO::Wrapper listAll(const VehicleQuery::Wrapper& query, int64_t enterpriseId);
};
