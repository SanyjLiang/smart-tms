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
#ifndef _AGREEMENT_SERVICE_
#define _AGREEMENT_SERVICE_
#include <string>
#include "domain/vo/youlong/GetAgreementVO.h"

/**
 * Agreement business implementation.
 */
class AgreementService
{
public:
	/**
	 * Query the content of one agreement by its config type.
	 *
	 * @param type config key in t_system_config
	 * @return the agreement payload
	 * @throws std::invalid_argument when the type is empty
	 * @throws std::runtime_error when no config row exists for the type
	 */
	AgreementDTO::Wrapper getContentByType(const std::string& type);
};
#endif // !_AGREEMENT_SERVICE_
