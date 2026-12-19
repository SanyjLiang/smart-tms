#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may obtain a copy of the License at https://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
*/
#include "domain/dto/trailer/TrailerModifyDTO.h"
#include "domain/dto/PayloadDTO.h"

class TrailerWriteService
{
public:
    int64_t add(const TrailerAddDTO& form, const PayloadDTO& payload);
    bool modify(const TrailerModifyDTO& form, const PayloadDTO& payload);
};
