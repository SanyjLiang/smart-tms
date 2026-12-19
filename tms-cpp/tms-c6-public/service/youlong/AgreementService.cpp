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
#include "stdafx.h"
#include <stdexcept>
#include <string>
#include "AgreementService.h"
#include "../../dao/youlong/AgreementDAO.h"

AgreementDTO::Wrapper AgreementService::getContentByType(const std::string& type)
{
	if (type.empty())
	{
		throw std::invalid_argument("agreement type cannot be empty");
	}

	AgreementDAO dao;
	PtrSystemConfigDO row = dao.selectByConfigKey(type);
	if (!row)
	{
		throw std::runtime_error("agreement config was not found for type: " + type);
	}

	auto dto = AgreementDTO::createShared();
	dto->type = type;
	dto->content = row->getConfigValue();
	return dto;
}
