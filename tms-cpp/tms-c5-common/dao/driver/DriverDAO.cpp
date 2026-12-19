/*
 Copyright Zero One Star. All rights reserved.

 @Author: T
 @Date: 2026/11/28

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
#include "DriverDAO.h"

namespace
{
    class DriverMapper : public Mapper<PtrDriverDO>
    {
    public:
        PtrDriverDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<DriverDO>();
            data->setDriverId(rs->getInt64("driver_id"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setDriverName(rs->getString("driver_name"));
            data->setTelephone(rs->getString("telephone"));
            data->setGender(rs->getBoolean("gender"));
            data->setHomeAddress(rs->getString("home_address"));
            data->setPhoto(rs->getString("photo"));
            data->setDrivingLicense(rs->getString("driving_license"));
            data->setIdCardFrontPic(rs->getString("id_card_front_pic"));
            data->setIdCardBackPic(rs->getString("id_card_back_pic"));
            data->setIdCardEndlessFlag(rs->getBoolean("id_card_endless_flag"));
            data->setIdCardEffectiveStartDate(rs->getString("id_card_effective_start_date"));
            data->setIdCardEffectiveEndDate(rs->getString("id_card_effective_end_date"));
            data->setDrivingLicenseNo(rs->getString("driving_license_no"));
            data->setDrivingLicenseFrontPic(rs->getString("driving_license_front_pic"));
            data->setDrivingLicenseBackPic(rs->getString("driving_license_back_pic"));
            data->setLicenseFirstGetDate(rs->getString("license_first_get_date"));
            data->setValidPeriodFrom(rs->getString("valid_period_from"));
            data->setValidPeriodTo(rs->getString("valid_period_to"));
            data->setDrivingLicenseEndlessFlag(rs->getBoolean("driving_license_endless_flag"));
            data->setVehicleClass(rs->getString("vehicle_class"));
            data->setIssuingOrganizations(rs->getString("issuing_organizations"));
            data->setQualificationCertificatePic(rs->getString("qualification_certificate_pic"));
            data->setQualificationCertificate(rs->getString("qualification_certificate"));
            data->setQualificationCertificateStartDate(rs->getString("qualification_certificate_start_date"));
            data->setQualificationCertificateEndDate(rs->getString("qualification_certificate_end_date"));
            data->setStatus(rs->getInt("status"));
            data->setAuditStatus(rs->getInt("audit_status"));
            data->setDeletedFlag(rs->getBoolean("deleted_flag"));
            return data;
        }
    };

    class DriverNameMapper : public Mapper<PtrDriverDO>
    {
    public:
        PtrDriverDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<DriverDO>();
            data->setDriverId(rs->getInt64("driver_id"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setDriverName(rs->getString("driver_name"));
            data->setTelephone(rs->getString("telephone"));
            data->setStatus(rs->getInt("status"));
            data->setDeletedFlag(rs->getBoolean("deleted_flag"));
            return data;
        }
    };

    std::string buildCondition(const DriverNameQuery::Wrapper& query, int64_t enterpriseId, SqlParams& params)
    {
        std::string condition = " WHERE enterprise_id=? AND status=1 AND deleted_flag=0";
        SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
        if (query->driverName && !query->driverName->empty())
        {
            condition += " AND driver_name LIKE CONCAT('%',?,'%')";
            SQLPARAMS_PUSH(params, "s", std::string, query->driverName.getValue({}));
        }
        if (query->telephone && !query->telephone->empty())
        {
            condition += " AND telephone LIKE CONCAT('%',?,'%')";
            SQLPARAMS_PUSH(params, "s", std::string, query->telephone.getValue({}));
        }
        return condition;
    }
}

PtrDriverDO DriverDAO::queryById(int64_t driverId)
{
    const std::string sql = "SELECT driver_id,enterprise_id,driver_name,telephone,gender,home_address,photo,driving_license,"
                            "id_card_front_pic,id_card_back_pic,id_card_endless_flag,id_card_effective_start_date,"
                            "id_card_effective_end_date,driving_license_no,driving_license_front_pic,driving_license_back_pic,"
                            "license_first_get_date,valid_period_from,valid_period_to,driving_license_endless_flag,vehicle_class,"
                            "issuing_organizations,qualification_certificate_pic,qualification_certificate,"
                            "qualification_certificate_start_date,qualification_certificate_end_date,status,audit_status,deleted_flag "
                            "FROM t_driver WHERE driver_id=? AND deleted_flag=0 AND status=1";
    return sqlSession->executeQueryOne<PtrDriverDO>(sql, DriverMapper(), "%ll", driverId);
}

PtrDriverDO DriverDAO::queryById(int64_t driverId, int64_t enterpriseId)
{
    const std::string sql = "SELECT driver_id,enterprise_id,driver_name,telephone,gender,home_address,photo,driving_license,"
                            "id_card_front_pic,id_card_back_pic,id_card_endless_flag,id_card_effective_start_date,"
                            "id_card_effective_end_date,driving_license_no,driving_license_front_pic,driving_license_back_pic,"
                            "license_first_get_date,valid_period_from,valid_period_to,driving_license_endless_flag,vehicle_class,"
                            "issuing_organizations,qualification_certificate_pic,qualification_certificate,"
                            "qualification_certificate_start_date,qualification_certificate_end_date,status,audit_status,deleted_flag "
                            "FROM t_driver WHERE driver_id=? AND enterprise_id=? AND deleted_flag=0 AND status=1";
    return sqlSession->executeQueryOne<PtrDriverDO>(sql, DriverMapper(), "%ll%ll", driverId, enterpriseId);
}

uint64_t DriverDAO::countPage(const DriverNameQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    return sqlSession->executeQueryNumerical("SELECT COUNT(*) FROM t_driver" + buildCondition(query, enterpriseId, params), params);
}

std::list<PtrDriverDO> DriverDAO::selectPage(const DriverNameQuery::Wrapper& query, int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT driver_id,enterprise_id,driver_name,telephone,status,deleted_flag FROM t_driver" + buildCondition(query, enterpriseId, params) + " ORDER BY driver_id DESC";
    sql += " LIMIT " + std::to_string((query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10)) + "," + std::to_string(query->pageSize.getValue(10));
    return sqlSession->executeQuery<PtrDriverDO>(sql, DriverNameMapper(), params);
}
