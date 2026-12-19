#pragma once
#ifndef _LOG_DTO_
#define _LOG_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

namespace useSystemLogApiDTO {
    /**
 * 单据日志写入数据对象 
 */
    class DataTracerDTO : public oatpp::DTO
    {
        DTO_INIT(DataTracerDTO, DTO);

        // 单据ID (必填, int64)
        API_DTO_FIELD_DEFAULT(Int64, businessId, ZH_WORDS_GETTER("log.tracer.businessId"));
        // 单据类型 (必填, int32)
        API_DTO_FIELD_DEFAULT(Int32, businessType, ZH_WORDS_GETTER("log.tracer.businessType"));
        // 单据类型对应的中文 (必填, string)
        API_DTO_FIELD_DEFAULT(String, businessTypeDesc, ZH_WORDS_GETTER("log.tracer.businessTypeDesc"));

        // 操作类型 1保存 2更新 3删除 4审核 (必填, int32)
        API_DTO_FIELD_DEFAULT(Int32, operateType, ZH_WORDS_GETTER("log.tracer.operateType"));
        // 操作类型对应的中文 (必填, string)
        API_DTO_FIELD_DEFAULT(String, operateTypeDesc, ZH_WORDS_GETTER("log.tracer.operateTypeDesc"));

        // 操作内容 (非必填)
        API_DTO_FIELD_DEFAULT(String, operateContent, ZH_WORDS_GETTER("log.tracer.operateContent"));
        // 变更差异，统一 diff 文本 (非必填)
        API_DTO_FIELD_DEFAULT(String, diff, ZH_WORDS_GETTER("log.tracer.diff"));

        // 操作人ID (非必填, int64)
        API_DTO_FIELD_DEFAULT(Int64, operatorId, ZH_WORDS_GETTER("log.tracer.operatorId"));
        // 操作人名称 (非必填)
        API_DTO_FIELD_DEFAULT(String, operatorName, ZH_WORDS_GETTER("log.tracer.operatorName"));
        // 操作人类型 1员工 2司机 3货主 4系统 (非必填, int32)
        API_DTO_FIELD_DEFAULT(Int32, operatorType, ZH_WORDS_GETTER("log.tracer.operatorType"));
        // 操作人类型描述 (非必填)
        API_DTO_FIELD_DEFAULT(String, operatorTypeDesc, ZH_WORDS_GETTER("log.tracer.operatorTypeDesc"));

        // 额外信息，JSON 串 (非必填)
        API_DTO_FIELD_DEFAULT(String, extraData, ZH_WORDS_GETTER("log.tracer.extraData"));
        // 操作IP (非必填)
        API_DTO_FIELD_DEFAULT(String, ip, ZH_WORDS_GETTER("log.tracer.ip"));
        // 浏览器标识 (非必填)
        API_DTO_FIELD_DEFAULT(String, userAgent, ZH_WORDS_GETTER("log.tracer.userAgent"));
    };

    /**
     * 新增操作日志数据传输对象
     */
    class OperatorLogAddDTO : public oatpp::DTO
    {
        DTO_INIT(OperatorLogAddDTO, DTO);

        // 操作人ID (必填, int64)
        API_DTO_FIELD_DEFAULT(Int64, operateUserId, ZH_WORDS_GETTER("log.operator.operateUserId"));
        // 操作人名称 (必填, string)
        API_DTO_FIELD_DEFAULT(String, operateUserName, ZH_WORDS_GETTER("log.operator.operateUserName"));
        // 企业ID (必填, int64)
        API_DTO_FIELD_DEFAULT(Int64, enterpriseId, ZH_WORDS_GETTER("log.operator.enterpriseId"));

        // 操作模块 (必填, string)
        API_DTO_FIELD_DEFAULT(String, module, ZH_WORDS_GETTER("log.operator.module"));
        // 操作内容 (非必填)
        API_DTO_FIELD_DEFAULT(String, content, ZH_WORDS_GETTER("log.operator.content"));
        // 请求路径 (必填, string)
        API_DTO_FIELD_DEFAULT(String, url, ZH_WORDS_GETTER("log.operator.url"));

        // 请求方法 (非必填)
        API_DTO_FIELD_DEFAULT(String, method, ZH_WORDS_GETTER("log.operator.method"));
        // 请求参数 (非必填)
        API_DTO_FIELD_DEFAULT(String, param, ZH_WORDS_GETTER("log.operator.param"));

        // 请求结果 0失败 1成功 (必填, int32)
        API_DTO_FIELD_DEFAULT(Int32, successFlag, ZH_WORDS_GETTER("log.operator.successFlag"));
        // 失败原因 (非必填)
        API_DTO_FIELD_DEFAULT(String, failReason, ZH_WORDS_GETTER("log.operator.failReason"));

        // 请求IP地址 (非必填)
        API_DTO_FIELD_DEFAULT(String, ip, ZH_WORDS_GETTER("log.operator.ip"));
        // 浏览器标识 (非必填)
        API_DTO_FIELD_DEFAULT(String, userAgent, ZH_WORDS_GETTER("log.operator.userAgent"));
    };
    
    //新增单据日志响应DTO
    class DataTracerLogDTO : public oatpp::DTO
    {
        DTO_INIT(DataTracerLogDTO, DTO);

        // 状态码 (int32)
        API_DTO_FIELD_DEFAULT(Int32, code, ZH_WORDS_GETTER("response.code"));
        // 提示消息 (string)
        API_DTO_FIELD_DEFAULT(String, message, ZH_WORDS_GETTER("response.message"));
        // 数据对象 (这里是 string，通常用于返回一个简单的提示文本或 token 字符串等)
        API_DTO_FIELD_DEFAULT(String, data, ZH_WORDS_GETTER("response.data"));
        // 状态字符串 (string)
        API_DTO_FIELD_DEFAULT(String, status, ZH_WORDS_GETTER("response.status"));
    };

    //新增操作日志响应DTO
    class OperateLogDTO : public oatpp::DTO
    {
        DTO_INIT(OperateLogDTO, DTO);

        // 状态码 (int32)
        API_DTO_FIELD_DEFAULT(Int32, code, ZH_WORDS_GETTER("response.code"));
        // 提示消息 (string)
        API_DTO_FIELD_DEFAULT(String, message, ZH_WORDS_GETTER("response.message"));
        // 数据对象 (这里是 int64，例如新增成功后返回的自增 ID)
        API_DTO_FIELD_DEFAULT(Int64, data, ZH_WORDS_GETTER("response.data"));
        // 状态字符串 (string)
        API_DTO_FIELD_DEFAULT(String, status, ZH_WORDS_GETTER("response.status"));
    };


}

#include OATPP_CODEGEN_END(DTO)

#endif // !_LOG_DTO_