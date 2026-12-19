/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/05/15 11:27:44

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
#include "pch.h"
#include "../../../include/domain/dto/PayloadDTO.h"

std::string PayloadDTO::getCodeName(PayloadCode code)
{
	switch (code)
	{
	case PayloadCode::SUCCESS:
		return "SUCCESS";
	case PayloadCode::TOKEN_EXPIRED_ERROR:
		return "TOKEN_EXPIRED_ERROR";
	case PayloadCode::SIGNATUREFORMAT_ERROR:
		return "SIGNATUREFORMAT_ERROR";
	case PayloadCode::DECODE_ERROR:
		return "DECODE_ERROR";
	case PayloadCode::VERIFICATION_ERROR:
		return "VERIFICATION_ERROR";
	case PayloadCode::OTHER_ERROR:
		return "OTHER_ERROR";
	default:
		return "NONE";
	}
}

std::string PayloadDTO::getTokenPrefix()
{
	return "Bearer ";
}

PayloadDTO::PayloadDTO(std::string username, int64_t _exp, std::list<std::string> _authorities) :PayloadDTO()
{
	this->sub = username;
	this->exp = _exp;
	this->authorities = _authorities;
}

PayloadDTO::PayloadDTO()
{
	this->exp = 36000;
	this->Aud("manager");
	this->Iss("01xq");
	this->Sub("none");
	// 设置jti 使用当前时间戳作为jti的值
	this->Jti(std::to_string(time(nullptr)));
	this->setCode(PayloadCode::SUCCESS);
	// 注意：新增属性字段赋值默认值在后面补充即可
	this->setEnterpriseId(0);
	this->setUserType(1);
	this->setUserTypeDesc("none");
}

void PayloadDTO::putAuthority(std::string authstr)
{
	this->authorities.emplace_back(authstr);
}

void PayloadDTO::propToJwt(jwt::builder<jwt::default_clock, jwt::traits::kazuho_picojson>& builder) const
{
	// 转换权限列表
	picojson::array auth_array;
	// 将std::list转换为picojson::array
	for (const auto& auth : authorities) {
		auth_array.push_back(picojson::value(auth));
	}
	builder.set_payload_claim("roles", jwt::basic_claim<jwt::traits::kazuho_picojson>(auth_array));
	// 转换id
	builder.set_payload_claim("id", jwt::basic_claim<jwt::traits::kazuho_picojson>(id));

	// 提示：新增字段需要在后补充方法
	builder.set_payload_claim("enterpriseId", jwt::basic_claim<jwt::traits::kazuho_picojson>(picojson::value(enterpriseId)));
	builder.set_payload_claim("userType", picojson::value(static_cast<int64_t>(userType)));
	builder.set_payload_claim("userTypeDesc", jwt::basic_claim<jwt::traits::kazuho_picojson>(userTypeDesc));
}

void PayloadDTO::propToPayload(const jwt::decoded_jwt<jwt::traits::kazuho_picojson>& decoded)
{
	// 获取payload claims (返回picojson::object)
	const auto& claims = decoded.get_payload_json();
	// 转换权限列表
	if (claims.count("roles")) {
		const auto& auth_value = claims.at("roles");
		// 从picojson数组中提取
		if (auth_value.is<picojson::array>()) {
			try {
				auto arr = auth_value.get<picojson::array>();
				for (const auto& item : arr) {
					if (item.is<std::string>()) {
						putAuthority(item.get<std::string>());
					}
				}
			}
			catch (const std::exception& e) {
				std::cerr << "Error parsing authorities: " << e.what() << std::endl;
			}
		}
	}
	// 转换id（数字类型或字符串类型）
	if (claims.count("id")) {
		const auto& id_value = claims.at("id");
		try {
			// 尝试作为字符串
			if (id_value.is<std::string>()) {
				setId(id_value.get<std::string>());
			}
			// 尝试作为整数
			else if (id_value.is<int64_t>()) {
				setId(std::to_string(id_value.get<int64_t>()));
			}
		}
		catch (const std::exception& e) {
			std::cerr << "Error parsing id: " << e.what() << std::endl;
		}
	}

	// 提示：新增字段需要在后补充方法
	if (claims.count("enterpriseId")) {
		const auto& enterprise_value = claims.at("enterpriseId");
		try {
			// 尝试作为字符串
			if (enterprise_value.is<std::string>()) {
				setEnterpriseId(std::stoll(enterprise_value.get<std::string>()));
			}
			// 尝试作为整数
			else if (enterprise_value.is<int64_t>()) {
				setEnterpriseId(enterprise_value.get<int64_t>());
			}
		}
		catch (const std::exception& e) {
			std::cerr << "Error parsing enterpriseId: " << e.what() << std::endl;
		}
	}
	if (claims.count("userType")) {
		const auto& user_type_value = claims.at("userType");
		try {
			// 尝试作为字符串
			if (user_type_value.is<std::string>()) {
				setUserType(std::stoi(user_type_value.get<std::string>()));
			}
			// 尝试作为整数
			else if (user_type_value.is<int64_t>()) {
				setUserType(static_cast<int32_t>(user_type_value.get<int64_t>()));
			}
		} catch (const std::exception& e) {
			std::cerr << "Error parsing userType: " << e.what() << std::endl;
		}
	}
	if (claims.count("userTypeDesc")) {
		const auto& user_type_desc_value = claims.at("userTypeDesc");
		try {
			// 尝试作为字符串
			if (user_type_desc_value.is<std::string>()) {
				setUserTypeDesc(user_type_desc_value.get<std::string>());
			}
		} catch (const std::exception& e) {
			std::cerr << "Error parsing userTypeDesc: " << e.what() << std::endl;
		}
	}
}