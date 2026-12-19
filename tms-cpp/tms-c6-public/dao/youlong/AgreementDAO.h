#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: youlong
 @Date: 2026/11/30 20:00:00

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
#ifndef _AGREEMENT_DAO_
#define _AGREEMENT_DAO_
#include <cstdint>
#include <string>
#include <memory>
#include "BaseDAO.h"
#include "../../domain/do/youlong/SystemConfigDO.h"

/**
 * Database access object for t_system_config.
 */
class AgreementDAO : public BaseDAO
{
public:
	// Query one config row by config_key, returns nullptr when not found.
	PtrSystemConfigDO selectByConfigKey(const std::string& configKey);
};
#endif // !_AGREEMENT_DAO_