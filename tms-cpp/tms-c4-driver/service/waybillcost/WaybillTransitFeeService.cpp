#include "stdafx.h"
#include "WaybillTransitFeeService.h"

#include "dao/waybillcost/WaybillCostDAO.h"
GetWaybillTransitFeeDetailVO::Wrapper
WaybillTransitFeeService::getDetail(
    const WaybillTransitFeeDetailQuery::Wrapper& query)
{
    WaybillCostDAO dao;

    auto rows = dao.selectByWaybillId(
        query->waybillId.getValue(0)
    );

    auto vo = GetWaybillTransitFeeDetailVO::createShared();
    vo->waybillNo = query->waybillNo.getValue("");
    vo->list = {};

    double totalAmount = 0;
    double totalExpense = 0;
    double totalIncome = 0;

    for (auto& row : rows)
    {
        auto item = WaybillTransitCostItemVO::createShared();

        item->costId = row->getWaybillCostId();
        item->costType = std::to_string(row->getCostItemType());
        item->costTypeName = row->getCostItemName();
        item->costAmount = row->getCostAmount();
        item->costTime = row->getCreateTime();

        vo->list->push_back(item);

        totalAmount += row->getCostAmount();

        if (row->getCostAmount() >= 0)
        {
            totalExpense += row->getCostAmount();
        }
        else
        {
            totalIncome += -row->getCostAmount();
        }
    }

    vo->totalAmount = totalAmount;
    vo->totalExpense = totalExpense;
    vo->totalIncome = totalIncome;

    return vo;
}