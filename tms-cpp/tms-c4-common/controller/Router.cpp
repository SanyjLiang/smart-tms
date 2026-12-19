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
#include "My/MyController.h"
#include "waybill/AddLoadUnloadController.h"
#include "waybill/ModifyLoadUnloadController.h"
#include "waybill/LoadUnloadRecordListController.h"
#include "waybill/LoadUnloadDetailController.h"
#include "dataselect/DataSelectController.h"
#include "region/RegionController.h"
#include "owner/OwnerController.h"
#include "driver/DriverController.h"
#include "waybill/WaybillLeadSealController.h"
#include "waybill/WaybillLoadController.h"
#include "dict/DictController.h"
#include "CarouselController.h"
#include "ContactCustomerServiceController.h"
#include "WaybillDetailController.h"
#include "fleet/FleetController.h"
#include "bracket/BracketController.h"
#include "vehicle/VehicleController.h"
#include"FileController/FileController.h"
#include"NoticeController/NoticeController.h"
#include "file/FileAccessController.h"
#include "lookup/EmployeeNameController.h"

#ifdef CLOSE_SWAGGER_DOC
#define ROUTER_SIMPLE_BIND(__CLASS__) \
router->addController(__CLASS__::createShared())
#else
#define ROUTER_SIMPLE_BIND(__CLASS__) \
BIND_CONTROLLER(docEndpoints, router, __CLASS__)
#endif

Router::Router(Endpoints* docEndpoints, HttpRouter* router)
{
	this->docEndpoints = docEndpoints; // Documentation Endpoints：保�?Swagger 文档端点集合
	this->router = router; // HTTP Router：保�?HTTP 路由�?
}

void Router::initRouter() 
{
	// #TIP: Add system extension route definitions below
	ROUTER_SIMPLE_BIND(MyController);
	ROUTER_SIMPLE_BIND(AddLoadUnloadController);
	ROUTER_SIMPLE_BIND(ModifyLoadUnloadController);
	ROUTER_SIMPLE_BIND(LoadUnloadRecordListController);
	ROUTER_SIMPLE_BIND(LoadUnloadDetailController);
	ROUTER_SIMPLE_BIND(DataSelectController);
	ROUTER_SIMPLE_BIND(RegionController);
	ROUTER_SIMPLE_BIND(OwnerController);
	ROUTER_SIMPLE_BIND(DriverController);
	ROUTER_SIMPLE_BIND(WaybillLeadSealController);
	ROUTER_SIMPLE_BIND(WaybillLoadController);
	ROUTER_SIMPLE_BIND(DictController);
	ROUTER_SIMPLE_BIND(CarouselController);
	ROUTER_SIMPLE_BIND(ContactCustomerServiceController);
	ROUTER_SIMPLE_BIND(WaybillDetailController);
	ROUTER_SIMPLE_BIND(FleetController);
	ROUTER_SIMPLE_BIND(BracketController);
	ROUTER_SIMPLE_BIND(VehicleController);
	ROUTER_SIMPLE_BIND(FileController);
	ROUTER_SIMPLE_BIND(NoticeController);
	ROUTER_SIMPLE_BIND(EmployeeNameController);
	ROUTER_SIMPLE_BIND(FileAccessController);
}
