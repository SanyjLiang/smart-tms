#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: liwo
 @Date: 2026/12/13 12:40:00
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
#ifndef _AGREEMENT_SERVICE_H_
#define _AGREEMENT_SERVICE_H_

#include "domain/vo/agreement_vo.hpp"

//协议服务：从 t_system_config 按 key 读取协议正文
class AgreementService
{
public:
	//type 取 user_agreement 或 privacy_agreement
	AgreementVO::Wrapper getContentByType(const std::string& type);
};

#endif // !_AGREEMENT_SERVICE_H_
