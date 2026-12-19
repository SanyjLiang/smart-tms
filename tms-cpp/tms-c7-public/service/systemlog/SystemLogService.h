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
#ifndef _SYSTEM_LOG_SERVICE_H_
#define _SYSTEM_LOG_SERVICE_H_

#include <cstdint>
#include <string>
#include "domain/dto/PayloadDTO.h"

/**
 * 向系统日志服务（j2）上报业务操作日志和单据日志。
 * 远程调用失败时仅记录本地错误日志，不影响主业务结果返回。
 */
class SystemLogService
{
public:
	/**
	 * 新增操作日志（写入远程服务的 t_operate_log 表）。
	 * @param payload: 登录凭证负载，从中提取操作人ID、操作人名称和企业ID
	 * @param module: 业务模块名称（如：运单、文件管理）
	 * @param content: 操作内容（如：修改铅封号）
	 * @param url: 当前接口请求路径
	 * @param method: 当前接口请求方法
	 * @param param: 请求参数文本
	 * @param success: 业务是否执行成功
	 * @param failReason: 失败原因（仅在失败时填写）
	 * @param ip: 请求IP地址，未知时可为空
	 * @param userAgent: 浏览器标识，未知时可为空
	 */
	void addOperateLog(const PayloadDTO& payload, const std::string& module,
		const std::string& content, const std::string& url, const std::string& method,
		const std::string& param, bool success, const std::string& failReason,
		const std::string& ip = std::string(), const std::string& userAgent = std::string());

	/**
	 * 新增单据操作日志（写入远程服务的 t_data_tracer 表）。
	 * @param payload: 登录凭证负载，从中提取操作人ID、操作人名称和操作人类型
	 * @param businessType: 单据类型（2车辆，3司机，5挂车，6运单等）
	 * @param businessId: 单据ID
	 * @param operateType: 操作类型（1保存，2更新，3删除，4审核）
	 * @param operateContent: 操作内容
	 * @param extraData: 额外信息（JSON字符串）
	 * @param diff: 变更差异文本
	 * @param ip: 请求IP地址，未知时可为空
	 * @param userAgent: 浏览器标识，未知时可为空
	 */
	void addDataTracerLog(const PayloadDTO& payload, int32_t businessType, uint64_t businessId,
		int32_t operateType, const std::string& operateContent,
		const std::string& extraData = std::string(), const std::string& diff = std::string(),
		const std::string& ip = std::string(), const std::string& userAgent = std::string());
};

#endif // !_SYSTEM_LOG_SERVICE_H_
