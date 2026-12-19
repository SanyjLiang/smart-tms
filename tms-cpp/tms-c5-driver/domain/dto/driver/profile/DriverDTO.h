#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yiqi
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

#ifndef _DRIVER_DTO_
#define _DRIVER_DTO_
#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Driver profile data transfer object.
 */
class DriverDTO : public oatpp::DTO
{
    DTO_INIT(DriverDTO, DTO);

    // Driver identity
    // Driver id
    API_DTO_FIELD_DEFAULT(String, driver_id, ZH_WORDS_GETTER("driver.field.id"));
    // Driver phone
    API_DTO_FIELD_DEFAULT(String, telephone, ZH_WORDS_GETTER("driver.field.telephone"));
    // Driver name
    API_DTO_FIELD_DEFAULT(String, driver_name, ZH_WORDS_GETTER("driver.field.driver_name"));
    // Driver photo
    API_DTO_FIELD_DEFAULT(String, photo, ZH_WORDS_GETTER("driver.field.photo"));

    // Identity card information
    // Identity card portrait image
    API_DTO_FIELD_DEFAULT(String, id_card_front_pic,
                          ZH_WORDS_GETTER("driver.field.id_card_front_pic"));
    // Identity card national emblem image
    API_DTO_FIELD_DEFAULT(String, id_card_back_pic,
                          ZH_WORDS_GETTER("driver.field.id_card_back_pic"));
    // Identity card number
    API_DTO_FIELD_DEFAULT(String, driving_license, ZH_WORDS_GETTER("driver.field.driving_license"));
    // Identity card address
    API_DTO_FIELD_DEFAULT(String, home_address, ZH_WORDS_GETTER("driver.field.home_address"));
    // Identity card validity start date
    API_DTO_FIELD_DEFAULT(String, id_card_effective_start_date,
                          ZH_WORDS_GETTER("driver.field.id_card_effective_start_date"));
    // Identity card validity end date
    API_DTO_FIELD_DEFAULT(String, id_card_effective_end_date,
                          ZH_WORDS_GETTER("driver.field.id_card_effective_end_date"));
    // Whether the identity card is permanently valid
    API_DTO_FIELD_DEFAULT(Boolean, id_card_endless_flag,
                          ZH_WORDS_GETTER("driver.field.id_card_endless_flag"));

    // Driving license information
    // Driving license front image
    API_DTO_FIELD_DEFAULT(String, driving_license_front_pic,
                          ZH_WORDS_GETTER("driver.field.driving_license_front_pic"));
    // Driving license back image
    API_DTO_FIELD_DEFAULT(String, driving_license_back_pic,
                          ZH_WORDS_GETTER("driver.field.driving_license_back_pic"));
    // Driving license number
    API_DTO_FIELD_DEFAULT(String, driving_license_no,
                          ZH_WORDS_GETTER("driver.field.driving_license_no"));
    // Permitted vehicle class
    API_DTO_FIELD_DEFAULT(String, vehicle_class, ZH_WORDS_GETTER("driver.field.vehicle_class"));
    // Issuing authority
    API_DTO_FIELD_DEFAULT(String, issuing_organizations,
                          ZH_WORDS_GETTER("driver.field.issuing_organizations"));
    // First driving license issue date
    API_DTO_FIELD_DEFAULT(String, license_first_get_date,
                          ZH_WORDS_GETTER("driver.field.license_first_get_date"));
    // Driving license validity start date
    API_DTO_FIELD_DEFAULT(String, valid_period_from,
                          ZH_WORDS_GETTER("driver.field.valid_period_from"));
    // Driving license validity end date
    API_DTO_FIELD_DEFAULT(String, valid_period_to, ZH_WORDS_GETTER("driver.field.valid_period_to"));
    // Whether the driving license is permanently valid
    API_DTO_FIELD_DEFAULT(Boolean, driving_license_endless_flag,
                          ZH_WORDS_GETTER("driver.field.driving_license_endless_flag"));

    // Qualification certificate information
    // Qualification certificate image
    API_DTO_FIELD_DEFAULT(String, qualification_certificate_pic,
                          ZH_WORDS_GETTER("driver.field.qualification_certificate_pic"));
    // Qualification certificate number
    API_DTO_FIELD_DEFAULT(String, qualification_certificate, ZH_WORDS_GETTER("driver.field.qualification_certificate"));
    // Qualification certificate validity start date
    API_DTO_FIELD_DEFAULT(String, qualification_certificate_start_date,
                          ZH_WORDS_GETTER("driver.field.qualification_certificate_start_date"));
    // Qualification certificate validity end date
    API_DTO_FIELD_DEFAULT(String, qualification_certificate_end_date,
                          ZH_WORDS_GETTER("driver.field.qualification_certificate_end_date"));

    // Tax registration information
    // Tax registrant name
    API_DTO_FIELD_DEFAULT(String, tax_name, ZH_WORDS_GETTER("driver.field.tax_name"));
    // Tax registrant identity card number
    API_DTO_FIELD_DEFAULT(String, tax_id_card, ZH_WORDS_GETTER("driver.field.tax_id_card"));
    // Tax registrant phone
    API_DTO_FIELD_DEFAULT(String, tax_phone, ZH_WORDS_GETTER("driver.field.tax_phone"));
    // Tax registrant address
    API_DTO_FIELD_DEFAULT(String, tax_address, ZH_WORDS_GETTER("driver.field.tax_address"));
    // Tax registrant identity card front image
    API_DTO_FIELD_DEFAULT(String, tax_id_card_front_attachment,
                          ZH_WORDS_GETTER("driver.field.tax_id_card_front_attachment"));

    // Login payload, filled by the controller
    CC_SYNTHESIZE(const PayloadDTO*, _payload, Payload);

public:
public:
    // Validate the update body, an empty string means valid.
    std::string validate() const
    {
        auto isDate = [](const String& value) {
            if (!value || (value->size() != 10 && value->size() != 19))
                return false;
            for (size_t i = 0; i < value->size(); ++i)
            {
                const bool separator = i == 4 || i == 7 || (value->size() == 19 && (i == 10 || i == 13 || i == 16));
                if (separator)
                {
                    const char expected = i == 10 ? ' ' : (i == 13 || i == 16 ? ':' : '-');
                    if (value->at(i) != expected)
                        return false;
                }
                else if (value->at(i) < '0' || value->at(i) > '9')
                    return false;
            }
            return true;
        };
        if (!driver_name || driver_name->find_first_not_of(" \t\r\n") == std::string::npos)
            return "driver_name is required.";
        if (driver_name->size() > 100)
            return "driver_name must not exceed 100 characters.";
        if (!telephone || telephone->empty())
            return "telephone is required.";
        const std::string phone = telephone.getValue({});
        if (phone.size() != 11 || phone.find_first_not_of("0123456789") != std::string::npos)
            return "telephone must contain exactly 11 digits.";
        if (home_address && home_address->size() > 200)
            return "home_address must not exceed 200 characters.";
        if (driving_license && driving_license->size() > 100)
            return "driving_license must not exceed 100 characters.";
        if (driving_license_no && driving_license_no->size() > 100)
            return "driving_license_no must not exceed 100 characters.";
        if (vehicle_class && vehicle_class->size() > 100)
            return "vehicle_class must not exceed 100 characters.";
        if (issuing_organizations && issuing_organizations->size() > 100)
            return "issuing_organizations must not exceed 100 characters.";
        if (qualification_certificate && qualification_certificate->size() > 255)
            return "qualification_certificate must not exceed 255 characters.";
        if (tax_name && tax_name->size() > 100)
            return "tax_name must not exceed 100 characters.";
        if (tax_phone && !tax_phone->empty())
        {
            const std::string taxPhone = tax_phone.getValue({});
            if (taxPhone.size() != 11 || taxPhone.find_first_not_of("0123456789") != std::string::npos)
                return "tax_phone must contain exactly 11 digits.";
        }
        if (tax_address && tax_address->size() > 200)
            return "tax_address must not exceed 200 characters.";
        if (id_card_effective_start_date && !id_card_effective_start_date->empty() && !isDate(id_card_effective_start_date))
            return "id_card_effective_start_date must use format YYYY-MM-DD.";
        if (id_card_effective_end_date && !id_card_effective_end_date->empty() && !isDate(id_card_effective_end_date))
            return "id_card_effective_end_date must use format YYYY-MM-DD.";
        if (license_first_get_date && !license_first_get_date->empty() && !isDate(license_first_get_date))
            return "license_first_get_date must use format YYYY-MM-DD.";
        if (valid_period_from && !valid_period_from->empty() && !isDate(valid_period_from))
            return "valid_period_from must use format YYYY-MM-DD.";
        if (valid_period_to && !valid_period_to->empty() && !isDate(valid_period_to))
            return "valid_period_to must use format YYYY-MM-DD.";
        if (qualification_certificate_start_date && !qualification_certificate_start_date->empty() && !isDate(qualification_certificate_start_date))
            return "qualification_certificate_start_date must use format YYYY-MM-DD.";
        if (qualification_certificate_end_date && !qualification_certificate_end_date->empty() && !isDate(qualification_certificate_end_date))
            return "qualification_certificate_end_date must use format YYYY-MM-DD.";
        if (id_card_effective_start_date && !id_card_effective_start_date->empty() &&
            id_card_effective_end_date && !id_card_effective_end_date->empty() &&
            (!id_card_endless_flag || !id_card_endless_flag.getValue(false)) &&
            id_card_effective_start_date.getValue({}) > id_card_effective_end_date.getValue({}))
            return "id_card_effective_end_date must not be earlier than the start date.";
        if (valid_period_from && !valid_period_from->empty() &&
            valid_period_to && !valid_period_to->empty() &&
            (!driving_license_endless_flag || !driving_license_endless_flag.getValue(false)) &&
            valid_period_from.getValue({}) > valid_period_to.getValue({}))
            return "valid_period_to must not be earlier than valid_period_from.";
        return "";
    }
};

/**
 * Driver profile update request.
 */
class DriverUpdateDTO : public DriverDTO
{
    DTO_INIT(DriverUpdateDTO, DriverDTO);
};


#include OATPP_CODEGEN_END(DTO)
#endif  // !_DRIVER_DTO_
