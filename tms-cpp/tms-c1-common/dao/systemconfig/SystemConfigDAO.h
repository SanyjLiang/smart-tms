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
#ifndef _SYSTEM_CONFIG_DAO_H_
#define _SYSTEM_CONFIG_DAO_H_

#include "BaseDAO.h"
#include "domain/do/systemconfig/SystemConfigDO.h"

//系统配置 DAO，用于按 key 查询配置值（用户协议、隐私条款等）
class SystemConfigDAO : public BaseDAO
{
public:
	//按配置键查询一条配置，查不到返回空指针
	PtrSystemConfigDO selectByKey(const std::string& configKey);
};

#endif // !_SYSTEM_CONFIG_DAO_H_
