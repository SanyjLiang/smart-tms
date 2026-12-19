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
#include "youlong/AreaController.h"
#include "youlong/AgreementController.h"
#include "ApiHelper.h"
#include "an/listDictName.h"
#include "freedom/DriverOilCardListController.h"
#include "freedom/DriverBankCardListController.h"
#include "freedom/FileDownloadController.h"
#include "zhufu/NoticeController.h"
#include "DuckGraham/data-select/DataSelectController.h"
#include "DuckGraham/file/FileController.h"
#include "DuckGraham/waybill/WaybillController.h"
#include "Re/WaybillController.h"
#include "Re/DataSelectController.h"
#include "lmz/wayBill/WayBillController.h"
#include "lmz/dataSelect/DataSelectController.h"
#include "hermir/NameSelectionController.h"
#include "hermir/WaybillVoucherController.h"
#include "D1LiNk/NoticeController.h"

/*-------------------------------------------Celine*/
#include"controller/Celine/waybill/WaybillController.h"
#include"controller/Celine/trailer/TrailerController.h"
#include"controller/Celine/file/FileUrlController.h"
/*-------------------------------------------Celine*/

/*-------------------------------------------cg*/
#include "controller/cg/FeedbackController.h"
#include "controller/cg/CustomerServiceController.h"
#include "controller/cg/HomeController.h"
/*-------------------------------------------cg*/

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
	ROUTER_SIMPLE_BIND(AreaController);
	ROUTER_SIMPLE_BIND(AgreementController);
	ROUTER_SIMPLE_BIND(DataSelectController);
	ROUTER_SIMPLE_BIND(FileController);
	ROUTER_SIMPLE_BIND(WaybillController);
	ROUTER_SIMPLE_BIND(ReWaybillController);
	ROUTER_SIMPLE_BIND(ReDataSelectController);
	ROUTER_SIMPLE_BIND(DictController);
	ROUTER_SIMPLE_BIND(DriverOilCardListController);
	ROUTER_SIMPLE_BIND(DriverBankCardListController);
	ROUTER_SIMPLE_BIND(FileDownloadController);
	ROUTER_SIMPLE_BIND(NoticeController);
	// #TIP: Add system extension route definitions below
	ROUTER_SIMPLE_BIND(LmzWaybillController);
	ROUTER_SIMPLE_BIND(LmzDataSelectController);
	ROUTER_SIMPLE_BIND(D1NoticeController);
	ROUTER_SIMPLE_BIND(WaybillVoucherController);
	ROUTER_SIMPLE_BIND(NameSelectionController);
	/*--------------------------Celine*/

	ROUTER_SIMPLE_BIND(CelineWaybillController);
	ROUTER_SIMPLE_BIND(TrailerController);
	ROUTER_SIMPLE_BIND(FileUrlController);

	/*--------------------------Celine*/

	/*--------------------------cg*/
	ROUTER_SIMPLE_BIND(FeedbackController);
	ROUTER_SIMPLE_BIND(CustomerServiceController);
	ROUTER_SIMPLE_BIND(HomeController);
	/*--------------------------cg*/

}
