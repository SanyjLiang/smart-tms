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
#include "ApiHelper.h"
#include "notice/NoticeController.h"
#include "profile/CustomerServiceController.h"
#include "profile/FeedbackController.h"
#include "profile/PrivacyPolicyController.h"
#include "profile/UserAgreementController.h"
#include "selection/AreaController.h"
#include "selection/DictController.h"
#include "selection/NameSelectionController.h"
#include "selection/NameListController.h"
#include "selection/VehicleListController.h"
#include "selection/BracketListController.h"
#include "selection/FleetListController.h"
#include "selection/CarCostCategoryListController.h"
#include "home/CarouselListController.h"
#include "waybill/WaybillDetailController.h"
#include "waybill/LoadUnloadRecordListController.h"
#include "waybill/LoadUnloadDetailController.h"
#include "waybill/WaybillCargoController.h"
#include "file/FileController.h"

// If the macro for disabling Swagger documentation is defined
#ifdef CLOSE_SWAGGER_DOC
// Simplified controller binding macro
#define ROUTER_SIMPLE_BIND(__CLASS__) \
router->addController(__CLASS__::createShared())
#else
// Simplified controller binding macro (with Swagger support)
#define ROUTER_SIMPLE_BIND(__CLASS__) \
BIND_CONTROLLER(docEndpoints, router, __CLASS__)
#endif

Router::Router(Endpoints* docEndpoints, HttpRouter* router)
{
	this->docEndpoints = docEndpoints;
	this->router = router;
}

void Router::initRouter()
{
	// #TIP: Add system extension route definitions below
	ROUTER_SIMPLE_BIND(NoticeController);
	ROUTER_SIMPLE_BIND(UserAgreementController);
	ROUTER_SIMPLE_BIND(PrivacyPolicyController);
	ROUTER_SIMPLE_BIND(FeedbackController);
	ROUTER_SIMPLE_BIND(CustomerServiceController);
	ROUTER_SIMPLE_BIND(AreaController);
	ROUTER_SIMPLE_BIND(NameSelectionController);
	ROUTER_SIMPLE_BIND(DictController);
	ROUTER_SIMPLE_BIND(NameListController);
	ROUTER_SIMPLE_BIND(VehicleListController);
	ROUTER_SIMPLE_BIND(BracketListController);
	ROUTER_SIMPLE_BIND(FleetListController);
	ROUTER_SIMPLE_BIND(CarCostCategoryListController);
	ROUTER_SIMPLE_BIND(CarouselListController);
	ROUTER_SIMPLE_BIND(WaybillDetailController);
	ROUTER_SIMPLE_BIND(LoadUnloadRecordListController);
	ROUTER_SIMPLE_BIND(LoadUnloadDetailController);
	ROUTER_SIMPLE_BIND(WaybillCargoController);
	ROUTER_SIMPLE_BIND(FileController);
}
