#pragma once
#include "domain/query/waybill/LoadUnloadDetailQuery.h"
#include "domain/query/waybill/LoadUnloadRecordListQuery.h"
#include "domain/dto/waybill/LoadUnloadDetailDTO.h"
#include "domain/dto/waybill/LoadUnloadRecordListItemDTO.h"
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

#include "WaybillApiService.h"
#include "dao/waybill/WaybillDAO.h"

class WaybillService final : public WaybillApiService
{
public:
    LoadUnloadDetailDTO::Wrapper queryLoadUnloadDetail(const LoadUnloadDetailQuery::Wrapper& query);
    LoadUnloadRecordListDTO::Wrapper queryLoadUnloadRecordList(const LoadUnloadRecordListQuery::Wrapper& query);

    WaybillCargoResult addCargo(const WaybillCargoDTO& cargo, const PayloadDTO& actor) override;
    WaybillCargoResult modifyCargo(const WaybillCargoEditDTO& cargo, const PayloadDTO& actor) override;
    WaybillSealResult modifySeal(const WaybillSealEditDTO& seal, const PayloadDTO& actor) override;
    WaybillDetailResult queryDetail(v_int64 waybillId, const PayloadDTO& actor) override;
private:
    WaybillCargoResult saveCargo(const WaybillCargoDTO& cargo, const PayloadDTO& actor,
        std::optional<std::uint64_t> voucherId);
};
