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
#include "controller/driver/bankcard/edit/BankCardEditController.h"
#include "controller/driver/bankcard/query/BankCardController.h"
#include "controller/driver/profile/DriverController.h"
#include "controller/driver/waybill/DriverWaybillController.h"
#include "controller/driver/waybill/WaybillAcceptController.h"
#include "controller/driver/waybill/WaybillCompleteController.h"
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
	// �ƶ�����ҳ�ֲ�ͼ
	// ��ϵ�ͷ�
	ROUTER_SIMPLE_BIND(BankCardEditController);
	// Loading/unloading voucher interfaces of the public module
	ROUTER_SIMPLE_BIND(BankCardController);
	ROUTER_SIMPLE_BIND(DriverController);
	// Data selection interfaces: child areas, shipper names and driver names
	// File handling interface: upload
	// Driver interfaces: waybill list, accept and complete
	ROUTER_SIMPLE_BIND(DriverWaybillController);
	ROUTER_SIMPLE_BIND(WaybillAcceptController);
	ROUTER_SIMPLE_BIND(WaybillCompleteController);
}
