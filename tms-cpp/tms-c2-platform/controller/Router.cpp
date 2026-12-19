/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/12/03 14:58:34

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
#include "Router.h"
#include "C2AuthorizeHandler.h"
#include "ApiHelper.h"
#include "driver/DriverController.h"
#include "trailer/TrailerController.h"
#include "trailer/TrailerRemoveController.h"
#include "vehicle/VehicleController.h"

Router::Router(Endpoints* docEndpoints, HttpRouter* router)
{
	this->docEndpoints = docEndpoints;
	this->router = router;
}

void Router::initRouter()
{
	const auto auth = std::make_shared<C2AuthorizeHandler>();
	const auto bindController = [this, &auth](const std::shared_ptr<ApiController>& controller) {
		controller->setDefaultAuthorizationHandler(auth);
		router->addController(controller);
#ifndef CLOSE_SWAGGER_DOC
		docEndpoints->append(controller->getEndpoints());
#endif
	};
	bindController(VehicleController::createShared());
	bindController(TrailerController::createShared());
	bindController(TrailerRemoveController::createShared());
	bindController(DriverController::createShared());
}
