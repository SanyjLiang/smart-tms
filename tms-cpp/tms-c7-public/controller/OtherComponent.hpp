#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/12/09 20:32:13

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
#ifndef _OTHERCOMMPONENT_H_
#define _OTHERCOMMPONENT_H_
#include "AbstractComponentReg.h"
#include "oatpp/web/client/HttpRequestExecutor.hpp"
#include "oatpp/network/tcp/client/ConnectionProvider.hpp"
#include <string>

/**
 * 其它 Oatpp 组件注册附件，后续如果需要附加其它组件可以在这里进行外部定义。
 */
class OtherComponent : public AbstractComponentReg
{
	// #TIP: 项目中需要注册其他组件在下面书写组件注册代码

	/**
	 * 系统日志服务（j2）请求执行器组件。
	 * 客户端将请求发送到下方配置的地址，部署地址变更时同步修改此处即可。
	 */
	OATPP_CREATE_COMPONENT(std::shared_ptr<oatpp::web::client::HttpRequestExecutor>, j2LogApiExecutor)("j2-log", [] {
		// 系统日志服务（j2）部署地址
		auto connectionProvider = oatpp::network::tcp::client::ConnectionProvider::createShared({ "106.15.76.149", 9004 });
		return oatpp::web::client::HttpRequestExecutor::createShared(connectionProvider);
		}());

};

#endif // _OTHERCOMMPONENT_H_