/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may obtain a copy of the License at https://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
*/
#include "stdafx.h"
#include "TrailerWriteService.h"
#include "dao/trailer/TrailerWriteDAO.h"
#include <charconv>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace {
int64_t userId(const PayloadDTO& payload)
{
    const auto text = payload.getId();
    int64_t id = 0;
    const auto parsed = std::from_chars(text.data(), text.data() + text.size(), id);
    if (parsed.ec != std::errc{} || parsed.ptr != text.data() + text.size() || id <= 0 || payload.getEnterpriseId() <= 0)
        throw std::invalid_argument("Invalid authenticated user or enterprise");
    return id;
}
std::string massText(double value)
{
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}
void fillForm(TrailerWriteDO& row, const TrailerAddDTO& form)
{
    if (form.shorthandCode) row.setShorthandCode(*form.shorthandCode);
    if (form.businessMode) row.setBusinessMode(form.businessMode.getValue(0));
    if (form.bracketNo) row.setBracketNo(*form.bracketNo);
    if (form.managerId) row.setManagerId(form.managerId.getValue(0));
    if (form.owner) row.setOwner(*form.owner);
    if (form.nature) row.setNature(*form.nature);
    if (form.vin) row.setVin(*form.vin);
    if (form.type) row.setType(*form.type);
    if (form.plateColorCode) row.setPlateColorCode(form.plateColorCode.getValue(0));
    if (form.weight) row.setWeight(massText(form.weight.getValue(0)));
    if (form.tonnage) row.setTonnage(massText(form.tonnage.getValue(0)));
    if (form.registerTime && !form.registerTime->empty()) row.setRegisterTime(*form.registerTime);
    if (form.issueTime && !form.issueTime->empty()) row.setIssueTime(*form.issueTime);
    if (form.drivingLicenseAttachment && !form.drivingLicenseAttachment->empty())
        row.setDrivingLicenseAttachment(*form.drivingLicenseAttachment->front()->fileKey);
    if (form.drivingLicenseEctypeAttachment && !form.drivingLicenseEctypeAttachment->empty())
        row.setDrivingLicenseEctypeAttachment(*form.drivingLicenseEctypeAttachment->front()->fileKey);
}
}

int64_t TrailerWriteService::add(const TrailerAddDTO& form, const PayloadDTO& payload)
{
    const auto creatorId = userId(payload);
    TrailerWriteDAO dao;
    const auto generated = dao.allocateId();
    if (!generated || generated > static_cast<uint64_t>(std::numeric_limits<int64_t>::max()))
        throw std::runtime_error("Unable to generate trailer ID");
    TrailerWriteDO row;
    fillForm(row, form);
    row.setBracketId(static_cast<int64_t>(generated));
    row.setEnterpriseId(payload.getEnterpriseId());
    row.setCreateUserId(creatorId);
    row.setCreateUserName(payload.getUsername());
    row.setCreateUserType(payload.getUserType());
    row.setCreateUserTypeDesc(payload.getUserTypeDesc());
    if (dao.insertTrailer(row) != 1) throw std::runtime_error("Trailer insert failed");
    return static_cast<int64_t>(generated);
}

bool TrailerWriteService::modify(const TrailerModifyDTO& form, const PayloadDTO& payload)
{
    const auto updaterId = userId(payload);
    if (!form.bracketId || form.bracketId->empty()) throw std::invalid_argument("Invalid trailer ID");
    const auto& text = *form.bracketId;
    int64_t bracketId = 0;
    const auto parsed = std::from_chars(text.data(), text.data() + text.size(), bracketId);
    if (parsed.ec != std::errc{} || parsed.ptr != text.data() + text.size() || bracketId <= 0)
        throw std::invalid_argument("Invalid trailer ID");
    TrailerWriteDO row;
    fillForm(row, form);
    row.setBracketId(bracketId);
    row.setEnterpriseId(payload.getEnterpriseId());
    row.setUpdateUserId(updaterId);
    row.setUpdateUserName(payload.getUsername());
    TrailerWriteDAO dao;
    if (!dao.existsById(payload.getEnterpriseId(), bracketId)) return false;
    if (dao.updateTrailer(row) != 0) return true;
    return dao.existsById(payload.getEnterpriseId(), bracketId);
}
