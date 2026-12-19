#pragma once
#ifndef _GOODSQUERY_H_
#define _GOODSQUERY_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 货物名称列表查询对象：对齐 c8 契约
// 说明：不继承 PageQuery，因为 PageQuery 把 pageIndex / pageSize 声明为必填，
//       而 c8 契约中这两个参数是可省略的（默认 1 和 10）。
class GoodsQuery : public oatpp::DTO
{
    DTO_INIT(GoodsQuery, DTO);

    // 页码，从 1 开始，省略时为 1
    DTO_FIELD(UInt64, pageIndex) = 1;
    DTO_FIELD_INFO(pageIndex) {
        info->description = ZH_WORDS_GETTER("cargo.field.pageIndex");
    }

    // 每页条数，1 至 100，省略时为 10
    DTO_FIELD(UInt64, pageSize) = 10;
    DTO_FIELD_INFO(pageSize) {
        info->description = ZH_WORDS_GETTER("cargo.field.pageSize");
    }

    // 货物名称关键词，按包含关系匹配
    DTO_FIELD(String, goodsKeyword);
    DTO_FIELD_INFO(goodsKeyword) {
        info->description = ZH_WORDS_GETTER("cargo.field.goodsKeyword");
    }

public:
    // 数据校验：返回空串表示通过；分页参数由 Controller 归一化
    std::string validate()
    {
        if (goodsKeyword && goodsKeyword->size() > 64)
            return u8"货物名称关键词不能超过64个字符";

        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_GOODSQUERY_H_