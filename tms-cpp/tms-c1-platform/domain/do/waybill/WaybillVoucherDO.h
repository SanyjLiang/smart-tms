#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: www
 @Date: 2025/11/24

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
#include "../DoInclude.h"

class WaybillVoucherDO : public BaseDO {
    // 凭证主键、所属运单和凭证类型
    MYSQL_SYNTHESIZE(std::int64_t, waybillVoucherId, WaybillVoucherId);
    MYSQL_SYNTHESIZE(std::int64_t, waybillId, WaybillId);
    MYSQL_SYNTHESIZE(std::int32_t, type, Type); // 1 装货，2 卸货，101 装箱，102 卸箱

    // 凭证附件、人车合影、磅单附件
    MYSQL_SYNTHESIZE(std::string, attachment, Attachment);
    MYSQL_SYNTHESIZE(std::string, sceneAttachment, SceneAttachment);
    MYSQL_SYNTHESIZE(std::string, poundListAttachment, PoundListAttachment);

    // 位置、经度、纬度、地区编码
    MYSQL_SYNTHESIZE(std::string, location, Location);
    MYSQL_SYNTHESIZE(std::string, longitude, Longitude);
    MYSQL_SYNTHESIZE(std::string, latitude, Latitude);
    MYSQL_SYNTHESIZE(std::string, adcode, Adcode);

    // 创建人和创建时间
    MYSQL_SYNTHESIZE(std::int64_t, createUserId, CreateUserId);
    MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
    MYSQL_SYNTHESIZE(std::int32_t, createUserType, CreateUserType);
    MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
    MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);

public:
    WaybillVoucherDO() : BaseDO("t_waybill_voucher") {

        MYSQL_ADD_FIELD_PK("waybill_voucher_id", "ll", waybillVoucherId);

        MYSQL_ADD_FIELD("waybill_id", "ll", waybillId);
        MYSQL_ADD_FIELD("type", "i", type);
        MYSQL_ADD_FIELD("attachment", "s", attachment);
        MYSQL_ADD_FIELD("scene_attachment", "s", sceneAttachment);
        MYSQL_ADD_FIELD("pound_list_attachment", "s", poundListAttachment);
        MYSQL_ADD_FIELD("location", "s", location);
        MYSQL_ADD_FIELD("longitude", "s", longitude);
        MYSQL_ADD_FIELD("latitude", "s", latitude);
        MYSQL_ADD_FIELD("adcode", "s", adcode);

        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);

        // SQL 给了默认时间，同时允许这一列为 NULL
        MYSQL_ADD_FIELD("create_time", "dt", createTime);
    }
};

typedef std::shared_ptr<WaybillVoucherDO> PtrWaybillVoucherDO;