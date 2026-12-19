#pragma once
#ifndef _ORDER_QUERY_
#define _ORDER_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include "domain/dto/PayloadDTO.h"
#include <cctype>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 订单分页查询对象
 */
class OrderQuery : public PageQuery
{
    DTO_INIT(OrderQuery, PageQuery);
    // 关键词（订单号或货主简称）
    API_DTO_FIELD_DEFAULT(String, orderKeyword, ZH_WORDS_GETTER("order.field.keywords"));
    // 订单状态
    API_DTO_FIELD_DEFAULT(String, statuses, ZH_WORDS_GETTER("order.field.status"));
    // 运输类型
    API_DTO_FIELD_DEFAULT(String, transportTypes, ZH_WORDS_GETTER("order.field.businessTypeCode"));
    // 创建日期（单日，yyyy-MM-dd）
    API_DTO_FIELD_DEFAULT(String, createdDate, ZH_WORDS_GETTER("order.field.createDate"));
    // Payload passed from Controller (auth context), not serialized
    CC_SYNTHESIZE(const PayloadDTO*, _payload, Payload);
public:
    //数据校验
	std::string validate() {
        if (pageIndex.getValue(1) < 1)
            return "pageIndex invalidate.";
        if (pageSize.getValue(10) < 1 || pageSize.getValue(10) > 100)
            return "pageSize invalidate.";
        if (orderKeyword && orderKeyword->length() > 50)
            return "orderKeyword is too long.";
        if (createdDate && !createdDate->empty() && !isValidDate(createdDate))
            return "createdDate invalidate.";
        if (statuses && !statuses->empty() && !isNumberList(statuses))
            return "statuses invalidate.";
        if (transportTypes && !transportTypes->empty() && !isNumberList(transportTypes))
            return "transportTypes invalidate.";
        return "";
	}
private:
    // 检查数据格式yyyy-MM-dd
    static bool isValidDate(const String& value)
    {
        const std::string text(value->c_str());
        if (text.size() != 10)
            return false;
        for (size_t i = 0; i < text.size(); ++i)
        {
            if (i == 4 || i == 7)
                continue;
            if (!isdigit(static_cast<unsigned char>(text[i])))
                return false;
        }
        return text[4] == '-' && text[7] == '-';
    }

	// 检查是不是按照逗号进行分割的数字列表
    static bool isNumberList(const String& value)
    {
        const std::string text(value->c_str());
        bool hasDigit = false;
        for (size_t i = 0; i < text.size(); ++i)
        {
            const char c = text[i];
            if (c == ',' || c == ' ')
                continue;
            if (!isdigit(static_cast<unsigned char>(c)))
                return false;
            hasDigit = true;
        }
        return hasDigit;
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_ORDER_QUERY_