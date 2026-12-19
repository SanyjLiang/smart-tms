#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/11/29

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

#include "domain/dto/waybill/LoadUnloadDetailDTO.h"
#include "domain/dto/waybill/WaybillCargoDTO.h"
#include "domain/dto/waybill/WaybillDetailDTO.h"
#include "domain/vo/waybill/ModifyLeadSealVO.h"
#include "domain/dto/PayloadDTO.h"
#include "ResultStatus.h"

struct WaybillCargoResult
{
    ResultStatus status;
    LoadUnloadDetailDTO::Wrapper data;
};

struct WaybillSealResult
{
    ResultStatus status;
    ModifyLeadSealVO::Wrapper data;
};

struct WaybillDetailResult
{
    ResultStatus status;
    WaybillDetailDTO::Wrapper data;
};

class WaybillApiService
{
public:
    virtual ~WaybillApiService() = default;

    virtual WaybillCargoResult addCargo(const WaybillCargoDTO& cargo, const PayloadDTO& actor) = 0;
    virtual WaybillCargoResult modifyCargo(const WaybillCargoEditDTO& cargo, const PayloadDTO& actor) = 0;
    virtual WaybillSealResult modifySeal(const WaybillSealEditDTO& seal, const PayloadDTO& actor) = 0;
    virtual WaybillDetailResult queryDetail(v_int64 waybillId, const PayloadDTO& actor) = 0;
};
