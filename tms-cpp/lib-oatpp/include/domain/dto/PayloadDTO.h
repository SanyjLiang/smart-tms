#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2023/02/22 20:18:53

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
#ifndef _PAYLOADDTO_H_
#define _PAYLOADDTO_H_
#include "jwt-cpp/jwt.h"
#include <list>

/**
 * 负载信息获取状态编码
 */
enum class PayloadCode
{
	// 信息验证处理成功
	SUCCESS,
	// Token已过期
	TOKEN_EXPIRED_ERROR,
	// 签名格式错误
	SIGNATUREFORMAT_ERROR,
	// 解密错误
	DECODE_ERROR,
	// 验证错误
	VERIFICATION_ERROR,
	// 其他错误
	OTHER_ERROR
};

/**
 * 负载信息实体类
 */
class PayloadDTO
{
public:
	// 获取状态码对应的枚举值名称
	static std::string getCodeName(PayloadCode code);
	// 获取凭证前缀
	static std::string getTokenPrefix();
private:
	// Token字符串对应的值
	std::string token;
	// 受众，一般存客户端id名称
	std::string aud;
	// 签发者
	std::string iss;
	// 主题,一般存用户名
	std::string sub;
	// 过期时间（注意：生成凭证的时候用它来指定有效秒数），是一个Unix时间戳
	int64_t exp;
	// 签发时间，是一个Unix时间戳
	int64_t iat;
	// 生效时间，是一个Unix时间戳
	int64_t nbf;
	// jwt id 唯一标识
	std::string jti;
	// 数据状态系信息
	PayloadCode code;
	// 用户编号
	std::string id;
	// 用户拥有的权限
	std::list<std::string> authorities;
	// TIP：新增属性字段在后面添加即可
	// 企业ID
	int64_t enterpriseId;
	// 用户类型 1 员工 2 司机 3 货主
	int32_t userType;
	// 用户类型描述
	std::string userTypeDesc;
public:
	PayloadDTO();
	/**
	 * 构造初始化
	 * @param username 用户名
	 * @param exp 过期时间，单位为秒
	 * @param _authorities 权限列表
	 */
	PayloadDTO(std::string username, int64_t exp, std::list<std::string> _authorities);
	// 获取Token字符串
	std::string getToken() const { return token; }
	// 设置Token字符串
	void setToken(std::string val) { token = val; }
	// 获取数据状态码信息
	PayloadCode getCode() const { return code; }
	// 设置数据状态码信息
	void setCode(PayloadCode val) { code = val; }
	
	// 标准属性字段的getter/setter
	std::string Aud() const { return aud; }
	void Aud(std::string val) { aud = val; }
	std::string Iss() const { return iss; }
	void Iss(std::string val) { iss = val; }
	std::string Sub() const { return sub; }
	void Sub(std::string val) { sub = val; }
	int64_t Exp() const { return exp; }
	void Exp(int64_t val) { exp = val; }
	int64_t Iat() const { return iat; }
	void Iat(int64_t val) { iat = val; }
	int64_t Nbf() const { return nbf; }
	void Nbf(int64_t val) { nbf = val; }
	std::string Jti() const { return jti; }
	void Jti(std::string val) { jti = val; }

	// 自定义属性字段的getter/setter
	std::string getUsername() const { return Sub(); }
	void setUsername(std::string val) { Sub(val); }
	std::string getId() const { return id; }
	void setId(std::string val) { id = val; }
	const std::list<std::string>& getAuthorities() const { return authorities; }
	void setAuthorities(std::list<std::string> val) { authorities = val; }
	// 注意：新增属性字段后需要补充getter/setter
	int64_t getEnterpriseId() const { return enterpriseId; }
	void setEnterpriseId(int64_t val) { enterpriseId = val; }
	int32_t getUserType() const { return userType; }
	void setUserType(int32_t val) { userType = val; }
	std::string getUserTypeDesc() const { return userTypeDesc; }
	void setUserTypeDesc(std::string val) { userTypeDesc = val; }

	// 添加权限
	void putAuthority(std::string authstr);
	
	// 将Payload的属性转换到jwt builder中
	// 注意：新增属性字段后需要维护此方法的定义
	void propToJwt(jwt::builder<jwt::default_clock, jwt::traits::kazuho_picojson>& builder) const;

	// 将jwt decoded_jwt的属性转换到Payload中
	// 注意：新增属性字段后需要维护此方法的定义
	void propToPayload(const jwt::decoded_jwt<jwt::traits::kazuho_picojson>& decoded);
};

#endif // !_PAYLOADDTO_H_