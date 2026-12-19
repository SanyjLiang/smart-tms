#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
 @Date: 2026/11/28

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
#ifndef _WAYBILLVOUCHER_MAPPER_
#define _WAYBILLVOUCHER_MAPPER_
#include "Mapper.h"
#include "../../domain/do/waybill/WaybillVoucherDO.h"

class PtrWaybillVoucherMapper : public Mapper<PtrWaybillVoucherDO>
{
public:
    PtrWaybillVoucherDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<WaybillVoucherDO>();
        data->setWaybillVoucherId(resultSet->getInt64("waybill_voucher_id"));

        // 旧记录的运单 ID 和类型可能为空，有值才填进 DO
        if (!resultSet->isNull("waybill_id")) {
            data->setWaybillId(resultSet->getInt64("waybill_id"));
        }
        if (!resultSet->isNull("type")) {
            data->setType(resultSet->getInt("type"));
        }
        if (!resultSet->isNull("attachment")) {
            data->setAttachment(resultSet->getString("attachment").asStdString());
        }
        if (!resultSet->isNull("scene_attachment")) {
            data->setSceneAttachment(
                resultSet->getString("scene_attachment").asStdString());
        }
        if (!resultSet->isNull("pound_list_attachment")) {
            data->setPoundListAttachment(
                resultSet->getString("pound_list_attachment").asStdString());
        }
        if (!resultSet->isNull("location")) {
            data->setLocation(resultSet->getString("location").asStdString());
        }
        if (!resultSet->isNull("latitude")) {
            data->setLatitude(resultSet->getString("latitude").asStdString());
        }
        if (!resultSet->isNull("longitude")) {
            data->setLongitude(resultSet->getString("longitude").asStdString());
        }
        if (!resultSet->isNull("create_time")) {
            data->setCreateTime(resultSet->getString("create_time").asStdString());
        }
        return data;
    }
};
#endif // !_WAYBILLVOUCHER_MAPPER_