/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/12/01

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
#include "OwnerService.h"
#include "dao/owner/OwnerDAO.h"

namespace
{
    // Upper bound of the page size, it protects the database from oversized page requests.
    const uint64_t MAX_PAGE_SIZE = 100;
    // Page size that is used when the client does not send a usable value.
    const uint64_t DEFAULT_PAGE_SIZE = 10;
}

OwnerNamePageDTO::Wrapper OwnerService::listOwnerNamePage(const OwnerQuery::Wrapper& query)
{
    auto pages = OwnerNamePageDTO::createShared();
    // The rows of an empty page are serialized as an empty array instead of null.
    pages->rows = {};
    if (!query)
    {
        return pages;
    }

    uint64_t pageIndex = query->pageIndex.getValue(1);
    uint64_t pageSize = query->pageSize.getValue(DEFAULT_PAGE_SIZE);
    if (pageIndex < 1) pageIndex = 1;
    if (pageSize < 1) pageSize = DEFAULT_PAGE_SIZE;
    if (pageSize > MAX_PAGE_SIZE) pageSize = MAX_PAGE_SIZE;
    pages->pageIndex = pageIndex;
    pages->pageSize = pageSize;

    OwnerDAO dao;
    const uint64_t total = dao.countByName(query);
    // The numeric wrappers of oatpp have to be assigned with an exact value type,
    // otherwise the assignment between the value and the wrapper type is ambiguous.
    pages->total = v_int64(total);
    pages->pages = v_int64(0);
    if (total == 0)
    {
        return pages;
    }

    pages->calcPages();
    // Reject pages beyond the result before multiplying to avoid unsigned overflow.
    if (pageIndex > static_cast<uint64_t>(pages->pages.getValue(0)))
    {
        return pages;
    }
    const uint64_t offset = (pageIndex - 1) * pageSize;
    auto owners = dao.selectPageByName(query, offset, pageSize);
    for (auto& owner : owners)
    {
        auto dto = OwnerNameDTO::createShared();
        // The shipper id is numeric in the table but its consumers treat the id as an opaque value.
        dto->shipperId = owner->getShipperId();
        dto->consignor = owner->getConsignor();
        pages->addData(dto);
    }
    return pages;
}
