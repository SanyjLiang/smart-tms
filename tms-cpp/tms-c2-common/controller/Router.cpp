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

#ifndef CLOSE_SWAGGER_DOC
#include "oatpp-swagger/Model.hpp"
#endif

#include "controller/mine/feedback_controller.hpp"
#include "controller/mine/agreement_controller.hpp"
#include "controller/oilcard/OilCardController.h"
#include "controller/driverbank/DriverBankController.h"
#include "controller/employee/EmployeeController.h"
#include "controller/file/FileController.h"
#include "controller/notice/NoticeController.h"
#include "controller/data_selection/DataSelectionController.h"
#include "controller/home/CarouselListController.h"
#include "controller/waybill/WaybillDetailController.h"
#include "controller/waybill/LoadUnloadRecordListController.h"
#include "controller/waybill/LoadUnloadDetailController.h"
#include "controller/waybill/AddLoadUnloadController.h"
#include "controller/waybill/ModifyLoadUnloadController.h"
#include "controller/waybill/ModifyLeadSealController.h"

Router::Router(Endpoints* docEndpoints, HttpRouter* router)
{
	this->docEndpoints = docEndpoints;
	this->router = router;
}

void Router::initRouter()
{
#ifndef CLOSE_SWAGGER_DOC
	OATPP_COMPONENT(std::shared_ptr<oatpp::swagger::DocumentInfo>, docInfo);
	if (!docInfo->servers || docInfo->servers->empty()) {
		auto server = oatpp::swagger::Server::createShared();
		server->url = "/";
		server->description = "Current service origin";
		docInfo->servers = std::make_shared<std::list<std::shared_ptr<oatpp::swagger::Server>>>();
		docInfo->servers->push_back(server);
	}
#endif
	const auto auth = std::make_shared<C2AuthorizeHandler>();
	const auto bindController = [this, &auth](const std::shared_ptr<ApiController>& controller) {
		controller->setDefaultAuthorizationHandler(auth);
		router->addController(controller);
#ifndef CLOSE_SWAGGER_DOC
		docEndpoints->append(controller->getEndpoints());
#endif
	};

	bindController(FeedbackController::createShared());
	bindController(AgreementController::createShared());
	bindController(OilCardController::createShared());
	bindController(DriverBankController::createShared());
	bindController(EmployeeController::createShared());
	bindController(FileController::createShared());
	bindController(NoticeController::createShared());
	bindController(DataSelectionController::createShared());
	bindController(CarouselListController::createShared());
	bindController(WaybillDetailController::createShared());
	bindController(LoadUnloadRecordListController::createShared());
	bindController(LoadUnloadDetailController::createShared());
	bindController(AddLoadUnloadController::createShared());
	bindController(ModifyLoadUnloadController::createShared());
	bindController(ModifyLeadSealController::createShared());

}
