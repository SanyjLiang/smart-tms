#pragma once
#ifndef _BUSINESSTYPEOPTIONDTO_H_
#define _BUSINESSTYPEOPTIONDTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 业务类型选项，类名与 c8 契约一致
class BusinessTypeOptionDTO : public oatpp::DTO
{
    DTO_INIT(BusinessTypeOptionDTO, DTO);

    // 业务类型ID
    DTO_FIELD(Int64, businessTypeId);
    DTO_FIELD_INFO(businessTypeId) {
        info->description = ZH_WORDS_GETTER("cargo.field.businessTypeId");
    }

    // 业务类型名称
    DTO_FIELD(String, businessTypeName);
    DTO_FIELD_INFO(businessTypeName) {
        info->description = ZH_WORDS_GETTER("cargo.field.businessTypeName");
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BUSINESSTYPEOPTIONDTO_H_