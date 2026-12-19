#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: ATMLuck
 @Date: 2026/11/19 23:57:00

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

#include "domain/dto/trailer/TrailerDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class TrailerFileDTO : public oatpp::DTO
{
    DTO_INIT(TrailerFileDTO, DTO);

    API_DTO_FIELD(String, fileKey, ZH_WORDS_GETTER("trailer.query-field.fileKey"), false, "bracket/license.jpg");
    API_DTO_FIELD(String, fileName, ZH_WORDS_GETTER("trailer.query-field.fileName"), false, "license.jpg");
    API_DTO_FIELD(String, fileUrl, ZH_WORDS_GETTER("trailer.query-field.fileUrl"), false, "/files/bracket/license.jpg");
};

class TrailerInsuranceDTO : public oatpp::DTO
{
    DTO_INIT(TrailerInsuranceDTO, DTO);

    API_DTO_FIELD(Int64, insuranceId, ZH_WORDS_GETTER("trailer.query-field.insuranceId"), false, 501);
    API_DTO_FIELD(String, policyNumber, ZH_WORDS_GETTER("trailer.query-field.policyNumber"), false, "POL-2026-0501");
    API_DTO_FIELD(Int32, insuranceType, ZH_WORDS_GETTER("trailer.query-field.insuranceType"), false, 1);
    API_DTO_FIELD(String, insuranceCompanyName, ZH_WORDS_GETTER("trailer.query-field.insuranceCompanyName"), false, "Example Insurance");
    API_DTO_FIELD(Float64, insuranceAmount, ZH_WORDS_GETTER("trailer.query-field.insuranceAmount"), false, 500000);
    API_DTO_FIELD(Float64, policyInsuranceAmount, ZH_WORDS_GETTER("trailer.query-field.policyInsuranceAmount"), false, 2200);
    API_DTO_FIELD(String, effectDate, ZH_WORDS_GETTER("trailer.query-field.effectDate"), false, "2026-07-01");
    API_DTO_FIELD(String, expireDate, ZH_WORDS_GETTER("trailer.query-field.expireDate"), false, "2027-06-30");
};

class TrailerDetailDTO : public TrailerDTO
{
    DTO_INIT(TrailerDetailDTO, TrailerDTO);

    API_DTO_FIELD(String, owner, ZH_WORDS_GETTER("trailer.query-field.owner"), false, "Example Logistics");
    API_DTO_FIELD(String, vin, ZH_WORDS_GETTER("trailer.query-field.vin"), false, "L123456789ABCDEFG");
    API_DTO_FIELD(Int32, plateColorCode, ZH_WORDS_GETTER("trailer.query-field.plateColorCode"), false, 2);
    API_DTO_FIELD(String, nature, ZH_WORDS_GETTER("trailer.query-field.nature"), false, "Freight");
    API_DTO_FIELD(String, issuingOrganizations, ZH_WORDS_GETTER("trailer.query-field.issuingOrganizations"), false, "Vehicle Administration");
    API_DTO_FIELD(String, registerTime, ZH_WORDS_GETTER("trailer.query-field.registerTime"), false, "2026-05-18");
    API_DTO_FIELD(String, issueTime, ZH_WORDS_GETTER("trailer.query-field.issueTime"), false, "2026-05-20");
    API_DTO_FIELD(String, expireTime, ZH_WORDS_GETTER("trailer.query-field.expireTime"), false, "2028-05-20");
    API_DTO_FIELD(List<TrailerFileDTO::Wrapper>, drivingLicensePic, ZH_WORDS_GETTER("trailer.query-field.drivingLicensePic"), false, {TrailerFileDTO::createShared()});
    API_DTO_FIELD(List<TrailerFileDTO::Wrapper>, drivingLicenseEctypePic, ZH_WORDS_GETTER("trailer.query-field.drivingLicenseEctypePic"), false, {});
    API_DTO_FIELD(List<TrailerFileDTO::Wrapper>, drivingLicenseAttachment, ZH_WORDS_GETTER("trailer.query-field.drivingLicenseAttachment"), false, {});
    API_DTO_FIELD(List<TrailerFileDTO::Wrapper>, drivingLicenseEctypeAttachment, ZH_WORDS_GETTER("trailer.query-field.drivingLicenseEctypeAttachment"), false, {});
    API_DTO_FIELD(List<TrailerInsuranceDTO::Wrapper>, insuranceList, ZH_WORDS_GETTER("trailer.query-field.insuranceList"), false, {});
    API_DTO_FIELD(String, auditRemark, ZH_WORDS_GETTER("trailer.query-field.auditRemark"), false, "Verified");
    API_DTO_FIELD(String, remark, ZH_WORDS_GETTER("trailer.query-field.remark"), false, "Container trailer");
};

#include OATPP_CODEGEN_END(DTO)
