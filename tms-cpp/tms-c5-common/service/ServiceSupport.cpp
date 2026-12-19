/*
 Copyright Zero One Star. All rights reserved.

 @Author: Mo
 @Date: 2026/11/29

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
#include "ServiceSupport.h"
#include "SimpleDateTimeFormat.h"
#include "dao/common/dataselection/EmployeeDAO.h"
#include "dao/driver/DriverDAO.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

namespace
{
    std::string toLower(std::string value)
    {
        std::transform(value.begin(), value.end(), value.begin(),
            [](unsigned char character) { return static_cast<char>(std::tolower(character)); });
        return value;
    }

    bool hasRole(const PayloadDTO& payload, const std::string& role)
    {
        const std::string expected = toLower(role);
        for (const auto& authority : payload.getAuthorities())
        {
            if (toLower(authority).find(expected) != std::string::npos)
                return true;
        }
        return false;
    }

    bool getActorId(const PayloadDTO& payload, int64_t& actorId)
    {
        if (service_support::parsePositiveId(payload.getId(), actorId))
            return true;
        return service_support::parsePositiveId(payload.getUsername(), actorId);
    }

    bool fillEmployee(const PayloadDTO& payload, service_support::ActorContext& context)
    {
        int64_t employeeId = 0;
        if (!getActorId(payload, employeeId))
            return false;
        auto employee = EmployeeDAO().queryById(employeeId);
        if (!employee)
            return false;
        context.actorId = employee->getEmployeeId();
        context.enterpriseId = employee->getEnterpriseId();
        context.userType = 1;
        context.actualName = employee->getActualName();
        const bool administrator = employee->getAdministratorFlag() == 1;
        context.userTypeDescription = administrator ? "Administrator" : "Employee";
        return context.enterpriseId > 0;
    }

    bool fillDriver(const PayloadDTO& payload, service_support::ActorContext& context)
    {
        int64_t driverId = 0;
        if (!getActorId(payload, driverId))
            return false;
        auto driver = DriverDAO().queryById(driverId);
        if (!driver)
            return false;
        context.actorId = driver->getDriverId();
        context.enterpriseId = driver->getEnterpriseId();
        context.userType = 2;
        context.actualName = driver->getDriverName();
        context.userTypeDescription = "Driver";
        return context.enterpriseId > 0;
    }
}

bool service_support::parsePositiveId(const std::string& value, int64_t& id)
{
    if (value.empty() || value.find_first_not_of("0123456789") != std::string::npos)
        return false;
    try
    {
        id = std::stoll(value);
        return id > 0;
    }
    catch (...)
    {
        return false;
    }
}

bool service_support::resolveEmployee(const PayloadDTO& payload, ActorContext& context)
{
    context = ActorContext{};
    return fillEmployee(payload, context);
}

bool service_support::resolveDriver(const PayloadDTO& payload, ActorContext& context)
{
    context = ActorContext{};
    return fillDriver(payload, context);
}

bool service_support::resolveActor(const PayloadDTO& payload, ActorContext& context)
{
    context = ActorContext{};
    if (hasRole(payload, "driver"))
        return fillDriver(payload, context);
    if (hasRole(payload, "employee") || hasRole(payload, "admin"))
        return fillEmployee(payload, context);
    return fillEmployee(payload, context) || fillDriver(payload, context);
}

std::string service_support::now()
{
    return SimpleDateTimeFormat::format();
}

std::string service_support::datePart(const std::string& dateTime)
{
    return dateTime.size() >= 10 ? dateTime.substr(0, 10) : dateTime;
}

std::string service_support::formatDecimal(double value, int precision)
{
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(precision) << value;
    return stream.str();
}

std::string service_support::maskMiddle(const std::string& value, size_t prefix, size_t suffix)
{
    if (value.empty())
        return value;
    if (value.size() <= prefix + suffix)
    {
        if (value.size() <= 2)
            return std::string(value.size(), '*');
        return value.substr(0, 1) + std::string(value.size() - 2, '*') + value.substr(value.size() - 1);
    }
    return value.substr(0, prefix) + std::string(value.size() - prefix - suffix, '*') + value.substr(value.size() - suffix);
}

std::string service_support::joinFileKeys(const oatpp::List<oatpp::String>& values)
{
    std::string result;
    if (!values)
        return result;
    for (const auto& value : *values)
    {
        if (!value || value->empty())
            continue;
        if (!result.empty())
            result.push_back(',');
        result += value.getValue({});
    }
    return result;
}