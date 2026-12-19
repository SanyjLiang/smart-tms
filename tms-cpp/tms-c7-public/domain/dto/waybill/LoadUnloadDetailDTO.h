#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: yeyushengfan
 @Date: 2026/11/20

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_LOAD_UNLOAD_DETAIL_DTO_H
#define WAYBILL_LOAD_UNLOAD_DETAIL_DTO_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class LoadUnloadDetailDTO : public oatpp::DTO
{
    DTO_INIT(LoadUnloadDetailDTO, DTO);

    DTO_FIELD(UInt64, voucherId);
    DTO_FIELD_INFO(voucherId) { info->description = ZH_WORDS_GETTER("waybill.field.voucher-id"); }
    DTO_FIELD(UInt64, waybillId);
    DTO_FIELD_INFO(waybillId) { info->description = ZH_WORDS_GETTER("waybill.field.waybill-id"); }
    DTO_FIELD(Int32, type);
    DTO_FIELD_INFO(type) { info->description = ZH_WORDS_GETTER("waybill.field.load-unload-type"); }
    DTO_FIELD(String, location);
    DTO_FIELD_INFO(location) { info->description = ZH_WORDS_GETTER("waybill.field.location"); }
    DTO_FIELD(String, longitude);
    DTO_FIELD_INFO(longitude) { info->description = ZH_WORDS_GETTER("waybill.field.longitude"); }
    DTO_FIELD(String, latitude);
    DTO_FIELD_INFO(latitude) { info->description = ZH_WORDS_GETTER("waybill.field.latitude"); }
    DTO_FIELD(String, attachment);
    DTO_FIELD_INFO(attachment) { info->description = ZH_WORDS_GETTER("waybill.field.attachment"); }
    DTO_FIELD(String, sceneAttachment);
    DTO_FIELD_INFO(sceneAttachment) { info->description = ZH_WORDS_GETTER("waybill.cargo-write.scene-attachment"); }
    DTO_FIELD(String, poundListAttachment);
    DTO_FIELD_INFO(poundListAttachment) { info->description = ZH_WORDS_GETTER("waybill.cargo-write.pound-list-attachment"); }
    DTO_FIELD(Float64, poundWeight);
    DTO_FIELD_INFO(poundWeight) { info->description = ZH_WORDS_GETTER("waybill.field.pound-weight"); }
    DTO_FIELD(String, operateTime);
    DTO_FIELD_INFO(operateTime) { info->description = ZH_WORDS_GETTER("waybill.field.operate-time"); }
};

#include OATPP_CODEGEN_END(DTO)

#endif // WAYBILL_LOAD_UNLOAD_DETAIL_DTO_H
