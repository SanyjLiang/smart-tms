#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lixiangwan
 @Date: 2026/12/12 22:00:00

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

#include "domain/vo/my/AgreementVO.h"
#include <string>

/**
 * Business logic of agreement interfaces.
 */
class AgreementService
{
public:
	/**
	 * Query agreement content and convert it into a view object.
	 * @param configKey config_key of the agreement body, e.g. user_agreement
	 * @param type agreement type returned to the client, e.g. user_agreement or privacy
	 * @return filled view object
	 * @throws std::runtime_error when the configuration is missing or incomplete
	 */
	AgreementVO::Wrapper query(const std::string& configKey, const std::string& type);
};

#endif // !_AGREEMENT_SERVICE_
