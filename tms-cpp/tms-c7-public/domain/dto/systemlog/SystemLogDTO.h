#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
 @Date: 2026/12/11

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
#ifndef _SYSTEM_LOG_DTO_H_
#define _SYSTEM_LOG_DTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 远程“新增操作日志”接口（j2 /syslog/operate-log/add）请求体。
 */
class OperateLogAddDTO : public oatpp::DTO
{
	DTO_INIT(OperateLogAddDTO, DTO);

	// 操作人ID
	DTO_FIELD(Int64, operateUserId);
	// 操作人名称
	DTO_FIELD(String, operateUserName);
	// 企业ID
	DTO_FIELD(Int64, enterpriseId);
	// 业务模块（如：运单、文件管理、意见反馈）
	DTO_FIELD(String, module);
	// 操作内容（如：修改铅封号）
	DTO_FIELD(String, content);
	// 请求路径
	DTO_FIELD(String, url);
	// 请求方法
	DTO_FIELD(String, method);
	// 请求参数
	DTO_FIELD(String, param);
	// 请求结果：0失败，1成功
	DTO_FIELD(Int32, successFlag);
	// 失败原因（请求失败时填写）
	DTO_FIELD(String, failReason);
	// 请求IP地址
	DTO_FIELD(String, ip);
	// 浏览器标识（User-Agent）
	DTO_FIELD(String, userAgent);
};

/**
 * 远程“新增单据操作日志”接口（j2 /syslog/data/tracer/log/add）请求体。
 */
class DataTracerAddDTO : public oatpp::DTO
{
	DTO_INIT(DataTracerAddDTO, DTO);

	// 单据ID
	DTO_FIELD(Int64, businessId);
	// 单据类型：1货主，2车辆，3司机，4车队，5挂车，6运单
	DTO_FIELD(Int32, businessType);
	// 单据类型中文描述
	DTO_FIELD(String, businessTypeDesc);
	// 操作类型：1保存，2更新，3删除，4审核
	DTO_FIELD(Int32, operateType);
	// 操作类型中文描述
	DTO_FIELD(String, operateTypeDesc);
	// 操作内容
	DTO_FIELD(String, operateContent);
	// 变更差异文本
	DTO_FIELD(String, diff);
	// 操作人ID
	DTO_FIELD(Int64, operatorId);
	// 操作人名称
	DTO_FIELD(String, operatorName);
	// 操作人类型：1员工，2司机，3货主，4系统
	DTO_FIELD(Int32, operatorType);
	// 操作人类型描述
	DTO_FIELD(String, operatorTypeDesc);
	// 额外信息（JSON字符串）
	DTO_FIELD(String, extraData);
	// 操作IP地址
	DTO_FIELD(String, ip);
	// 浏览器标识（User-Agent）
	DTO_FIELD(String, userAgent);
};

/**
 * 远程日志接口返回 Long 类型数据的响应体。
 */
class SystemLogJsonVOLongDTO : public oatpp::DTO
{
	DTO_INIT(SystemLogJsonVOLongDTO, DTO);

	DTO_FIELD(Int32, code);
	DTO_FIELD(String, message);
	DTO_FIELD(Int64, data);
};

/**
 * 远程日志接口返回 String 类型数据的响应体。
 */
class SystemLogJsonVOStringDTO : public oatpp::DTO
{
	DTO_INIT(SystemLogJsonVOStringDTO, DTO);

	DTO_FIELD(Int32, code);
	DTO_FIELD(String, message);
	DTO_FIELD(String, data);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_SYSTEM_LOG_DTO_H_
