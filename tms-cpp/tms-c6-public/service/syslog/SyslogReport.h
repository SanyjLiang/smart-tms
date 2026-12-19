#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/11 23:40:00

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
#ifndef _SYSLOGREPORT_H_
#define _SYSLOGREPORT_H_

#include <cstdint>
#include <string>

#include "domain/dto/PayloadDTO.h"

// Business type codes, aligned with the syslog service data dictionary
constexpr int SYSLOG_BIZ_TYPE_WAYBILL = 6;   // 6 = waybill

// Operate type codes: 1 save, 2 update, 3 delete, 4 audit
constexpr int SYSLOG_OPERATE_SAVE = 1;
constexpr int SYSLOG_OPERATE_UPDATE = 2;

// Operator type codes: 1 employee, 2 driver, 3 shipper, 4 system
constexpr int SYSLOG_OPERATOR_SYSTEM = 4;

// Operator of one business operation
struct SyslogOperator
{
	std::string id;
	std::string name;
	int type = SYSLOG_OPERATOR_SYSTEM;
	std::string typeDesc;
	std::string token;
};

// Build the operator from the JWT payload; fall back to "system" when absent
SyslogOperator syslogOperatorFromPayload(const PayloadDTO& payload);

// Report one waybill operation to the syslog service.
// The syslog service is an independent service, so the call is a side channel:
// failures are only logged and never block the main business flow.
// businessId     waybill business id
// extraData      extra context in JSON form, e.g. {"waybill_no":"WB001"}
// operateType    see the operate type codes above
// operateContent business description, text comes from zh-dict.yaml
void reportWaybillOperateLog(const SyslogOperator& op, int64_t businessId,
	const std::string& extraData, int operateType, const std::string& operateContent);

#endif // !_SYSLOGREPORT_H_
