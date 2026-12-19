#pragma once
#include "stdafx.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class FeedbackVO : public oatpp::DTO {
    DTO_INIT(FeedbackVO, DTO)
    DTO_FIELD(oatpp::Int64, feedbackId);
    DTO_FIELD_INFO(feedbackId) {
        info->description = u8"\u53cd\u9988ID";
    }
    DTO_FIELD(oatpp::String, content);
    DTO_FIELD_INFO(content) {
        info->description = u8"\u53cd\u9988\u5185\u5bb9";
    }
    DTO_FIELD(oatpp::String, attachment);
    DTO_FIELD_INFO(attachment) {
        info->description = u8"\u53cd\u9988\u9644\u4ef6";
    }
    DTO_FIELD(oatpp::Int64, userId);
    DTO_FIELD_INFO(userId) {
        info->description = u8"\u7528\u6237ID";
    }
    DTO_FIELD(oatpp::String, userName);
    DTO_FIELD_INFO(userName) {
        info->description = u8"\u7528\u6237\u540d\u79f0";
    }
    DTO_FIELD(oatpp::Int64, departmentId);
    DTO_FIELD_INFO(departmentId) {
        info->description = u8"\u90e8\u95e8ID";
    }
    DTO_FIELD(oatpp::String, departmentName);
    DTO_FIELD_INFO(departmentName) {
        info->description = u8"\u90e8\u95e8\u540d\u79f0";
    }
    DTO_FIELD(oatpp::Int32, userType);
    DTO_FIELD_INFO(userType) {
        info->description = u8"\u7528\u6237\u7c7b\u578b";
    }
    DTO_FIELD(oatpp::String, userTypeDesc);
    DTO_FIELD_INFO(userTypeDesc) {
        info->description = u8"\u7528\u6237\u7c7b\u578b\u63cf\u8ff0";
    }
    DTO_FIELD(oatpp::String, createTime);
    DTO_FIELD_INFO(createTime) {
        info->description = u8"\u521b\u5efa\u65f6\u95f4";
    }
    DTO_FIELD(oatpp::String, updateTime);
    DTO_FIELD_INFO(updateTime) {
        info->description = u8"\u66f4\u65b0\u65f6\u95f4";
    }
};

#include OATPP_CODEGEN_END(DTO)
