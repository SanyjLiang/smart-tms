/*
 Copyright Zero One Star. All rights reserved.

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
#include "AgreementService.h"

#include "dao/systemconfig/SystemConfigDAO.h"

AgreementVO::Wrapper AgreementService::getContentByType(const std::string& type)
{
    // Validate the agreement type.
    if (type.empty())
    {
        throw std::invalid_argument("agreement type cannot be empty");
    }

    SystemConfigDAO dao;
    // Query the system configuration by agreement type.
    const auto config = dao.selectByKey(type);
    if (!config)
    {
        // Include the requested type in the error message.
        throw std::runtime_error("agreement config was not found for type: " + type);
    }

    auto result = AgreementVO::createShared();
    // Build the response object.
    result->type = type;
    result->content = config->getConfigValue();
    return result;
}
