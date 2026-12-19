/*
 Copyright Zero One Star. All rights reserved.

 @Author: youlong
 @Date: 2026/11/30 20:00:00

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
#include <stdexcept>
#include <string>
#include "AgreementController.h"
#include "service/youlong/AgreementService.h"

GetAgreementJsonVO::Wrapper AgreementController::execGetAgreement(const std::string& type)
{
	auto jvo = GetAgreementJsonVO::createShared();
	try
	{
		jvo->success(AgreementService().getContentByType(type));
	}
	catch (const std::invalid_argument& e)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = e.what();
	}
	catch (const std::runtime_error& e)
	{
		jvo->init(nullptr, RS_FAIL);
		jvo->message = e.what();
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("AgreementController", "getContentByType failed: %s", e.what());
		jvo->init(nullptr, RS_SERVER_ERROR);
		jvo->message = e.what();
	}
	return jvo;
}
