/*
 完成者：George
 模块：tms-c4-common
 说明：接口文档阶段，只定义接口与数据结构，不实现 service / dao
*/

#include "stdafx.h"
#include "DictController.h"
#include "service/dict/DictService.h"

DictValueListVO::Wrapper DictController::execQueryDictNameList(const DictNameQuery::Wrapper& query)
{
	// validate, return the unified error response when invalid
	auto errMsg = query ? query->validate() : "query required";
	if (!errMsg.empty())
	{
		auto vo = DictValueListVO::createShared();
		vo->init(nullptr, ResultStatus(errMsg, 9995));
		return vo;
	}

	// Step 3: query the database through the service layer
	const std::string code = query->dictKeyCode.getValue("");
	auto items = DictService::queryNameList(code, query->keyword.getValue(""));

	auto vo = DictValueListVO::createShared();
	for (const auto& item : items)
	{
		auto data = DictValueVO::createShared();
		data->dictValueId = item.dictValueId;
        data->valueCode = item.valueCode.c_str();
		data->valueName = item.valueName.c_str();
		data->sort = item.sort;
		vo->addData(data);
	}
	return vo;
}

DictValueListVO::Wrapper DictController::exampleDictNameList()
{
	auto vo = DictValueListVO::createShared();

	auto item1 = DictValueVO::createShared();
	item1->dictValueId = 1;
	item1->valueCode = "1";
	item1->valueName = "Loading";
	item1->sort = 1;
	vo->addData(item1);

	auto item2 = DictValueVO::createShared();
	item2->dictValueId = 2;
	item2->valueCode = "2";
	item2->valueName = "Unloading";
	item2->sort = 2;
	vo->addData(item2);

	return vo;
}