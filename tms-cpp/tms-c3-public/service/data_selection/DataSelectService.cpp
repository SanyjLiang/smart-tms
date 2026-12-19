/*
 Copyright Zero One Star. All rights reserved.

 @Author: VerdandiSkuld(Kugelblize)
 @Date: 2026/11/28 04:30:00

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
#include "DataSelectService.h"
#include "dao/data_selection/DictOptionDAO.h"
#include "dao/data_selection/AreaDAO.h"
#include "dao/data_selection/EmployeeDAO.h"

oatpp::List<DictOptionDTO::Wrapper> DataSelectService::listDictOptions(const std::string& dictKeyCode, const std::string& keyword)
{
    auto rows = oatpp::List<DictOptionDTO::Wrapper>::createShared();

    DictOptionDAO dao;
    std::list<DictValueDO> result = dao.selectByDictKey(dictKeyCode, keyword);
    for (auto& one : result)
    {
        auto dto = DictOptionDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO(dto, one, dictValueId, DictValueId, valueCode, ValueCode,
                                 valueName, ValueName, sort, Sort);
        rows->push_back(dto);
    }
    return rows;
}

oatpp::List<AreaNameDTO::Wrapper> DataSelectService::listAreaChildren(int parentCode, const std::string& areaName)
{
    auto rows = oatpp::List<AreaNameDTO::Wrapper>::createShared();

    AreaDAO dao;
    std::list<AreaDO> result = dao.selectChildren(parentCode, areaName);
    for (auto& one : result)
    {
        auto dto = AreaNameDTO::createShared();
        // areaCode is a string in the interface contract, keep the leading zeros of the code
        dto->areaCode = std::to_string(one.getAreaCode());
        dto->areaName = one.getAreaName();
        dto->subCount = one.getSubCount();
        rows->push_back(dto);
    }
    return rows;
}

oatpp::List<EmployeeNameDTO::Wrapper> DataSelectService::listEmployeeNames(const std::string& actualName, int64_t departmentId, int64_t enterpriseId)
{
    auto rows = oatpp::List<EmployeeNameDTO::Wrapper>::createShared();

    EmployeeDAO dao;
    std::list<EmployeeDO> result = dao.selectByCondition(actualName, departmentId, enterpriseId);
    for (auto& one : result)
    {
        auto dto = EmployeeNameDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO(dto, one, employeeId, EmployeeId, actualName, ActualName);
        rows->push_back(dto);
    }
    return rows;
}
