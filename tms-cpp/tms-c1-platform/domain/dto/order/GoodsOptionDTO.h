#pragma once
#ifndef _GOODSOPTIONDTO_H_
#define _GOODSOPTIONDTO_H_

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 货物选项，类名与 c8 契约一致
class GoodsOptionDTO : public oatpp::DTO
{
    DTO_INIT(GoodsOptionDTO, DTO);

    // 货物ID
    DTO_FIELD(Int64, goodsId);
    DTO_FIELD_INFO(goodsId) {
        info->description = ZH_WORDS_GETTER("cargo.field.goodsId");
    }

    // 货物名称
    DTO_FIELD(String, goodsName);
    DTO_FIELD_INFO(goodsName) {
        info->description = ZH_WORDS_GETTER("cargo.field.goodsName");
    }

    // 货物类型
    DTO_FIELD(String, goodsType);
    DTO_FIELD_INFO(goodsType) {
        info->description = ZH_WORDS_GETTER("cargo.field.goodsType");
    }
};

#include OATPP_CODEGEN_END(DTO)

#include OATPP_CODEGEN_BEGIN(DTO)

// 货物分页结果
class GoodsPageDTO : public PageDTO<GoodsOptionDTO::Wrapper>
{
    DTO_INIT(GoodsPageDTO, PageDTO<GoodsOptionDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_GOODSOPTIONDTO_H_