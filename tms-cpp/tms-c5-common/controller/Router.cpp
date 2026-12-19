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
#include "controller/common/dataselection/EmployeeDataController.h"
#include "controller/common/file/FileDownloadController.h"
#include "controller/common/file/FileController.h"
#include "controller/common/notice/NoticeDetailController.h"
#include "controller/common/notice/NoticeEmployeeController.h"
#include "controller/common/home/PicController.h"
#include "controller/common/mine/CustomerServiceController.h"
#include "controller/common/mine/FeedbackController.h"
#include "controller/common/mine/PrivacyAgreementController.h"
#include "controller/common/mine/UserAgreementController.h"
#include "controller/common/dataselection/VehicleNameController.h"
#include "controller/common/dataselection/TrailerNameController.h"
#include "controller/common/dataselection/FleetNameController.h"
#include "controller/common/dataselection/CostCategoryController.h"
#include "controller/common/dataselection/DriverBankController.h"
#include "controller/common/dataselection/OilCardController.h"
#include "controller/common/waybill/WaybillVoucherModifyController.h"
#include "controller/common/waybill/WaybillSealNumberController.h"
#include "controller/common/dataselection/DictionaryNameController.h"
#include "controller/common/waybill/WaybillController.h"
#include "controller/common/waybill/WaybillVoucherController.h"
#include "controller/common/dataselection/AreaChildrenController.h"
#include "controller/common/dataselection/ShipperNameController.h"
#include "controller/common/dataselection/DriverNameController.h"
#include "controller/common/file/FileUploadController.h"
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
	ROUTER_SIMPLE_BIND(EmployeeDataController);
	ROUTER_SIMPLE_BIND(FileDownloadController);
	ROUTER_SIMPLE_BIND(FileController);
	ROUTER_SIMPLE_BIND(NoticeDetailController);
	ROUTER_SIMPLE_BIND(NoticeEmployeeController);
	// �ƶ�����ҳ�ֲ�ͼ
	ROUTER_SIMPLE_BIND(PicController);
	// ��ϵ�ͷ�
	ROUTER_SIMPLE_BIND(CustomerServiceController);
	ROUTER_SIMPLE_BIND(FeedbackController);
	ROUTER_SIMPLE_BIND(PrivacyAgreementController);
	ROUTER_SIMPLE_BIND(UserAgreementController);
	ROUTER_SIMPLE_BIND(VehicleNameController);
	ROUTER_SIMPLE_BIND(TrailerNameController);
	ROUTER_SIMPLE_BIND(FleetNameController);
	ROUTER_SIMPLE_BIND(CostCategoryController);
	ROUTER_SIMPLE_BIND(DriverBankController);
	ROUTER_SIMPLE_BIND(OilCardController);
	ROUTER_SIMPLE_BIND(WaybillVoucherModifyController);
	ROUTER_SIMPLE_BIND(WaybillSealNumberController);
	ROUTER_SIMPLE_BIND(DictionaryNameController);
	ROUTER_SIMPLE_BIND(WaybillController);
	// Loading/unloading voucher interfaces of the public module
	ROUTER_SIMPLE_BIND(WaybillVoucherController);
	// Data selection interfaces: child areas, shipper names and driver names
	ROUTER_SIMPLE_BIND(AreaChildrenController);
	ROUTER_SIMPLE_BIND(ShipperNameController);
	ROUTER_SIMPLE_BIND(DriverNameController);
	// File handling interface: upload
	ROUTER_SIMPLE_BIND(FileUploadController);
	// Driver interfaces: waybill list, accept and complete
}
