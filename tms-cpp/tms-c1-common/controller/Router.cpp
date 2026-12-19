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
#include "dataSelection/DataSelectionController_BetaBeta1412.h"
#include "dataSelection/DataSelectionController_Zone.h" 
#include "waybill/WaybillController.h"
#include"file/FileController.h"
#include"waybill/WaybillController_waterweed.h"


#include "driver/DriverBankController.h" 
#include "employee/EmployeeController.h" 



#include "fleet/FleetController.h"
#include "home/HomeController.h"
#include "notice/NoticeController.h"
#include "cost/CostCategoryController.h"
#include "oil/OilCardController.h"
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
	ROUTER_SIMPLE_BIND(DataSelectionController_BetaBeta1412);
	ROUTER_SIMPLE_BIND(WaybillController_waterweed);
	ROUTER_SIMPLE_BIND(WaybillController);
	ROUTER_SIMPLE_BIND(DataSelectionController_Zone);
	ROUTER_SIMPLE_BIND(MyController);
	ROUTER_SIMPLE_BIND(DriverBankController);
	ROUTER_SIMPLE_BIND(EmployeeController);
	
	ROUTER_SIMPLE_BIND(FileController);

	ROUTER_SIMPLE_BIND(FleetController);
	ROUTER_SIMPLE_BIND(CostCategoryController);
	ROUTER_SIMPLE_BIND(OilCardController);
ROUTER_SIMPLE_BIND(HomeController);
ROUTER_SIMPLE_BIND(NoticeController);
	
}
