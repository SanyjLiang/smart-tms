/*
 Copyright Zero One Star. All rights reserved.

 @Author: mooon
 @Date: 2026/11/25 18:00:00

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
#include "NoticeService.h"
#include "SqlSession.h"
#include "dao/notice/NoticeDAO.h"

#include <charconv>
#include <cstdint>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

namespace
{
    void checkReader(const PayloadDTO& payload)
    {
        if (payload.getEnterpriseId() <= 0 ||
            (payload.getUserType() != 1 && payload.getUserType() != 2)) {
            throw std::invalid_argument("Invalid notice reader");
        }
    }

    std::uint64_t parseId(const std::string& value)
    {
        std::uint64_t id = 0;
        const auto* end = value.data() + value.size();
        const auto parsed = std::from_chars(value.data(), end, id);
        if (parsed.ec != std::errc{} || parsed.ptr != end || id == 0) {
            throw std::invalid_argument("Expected a positive numeric ID");
        }
        return id;
    }

    void fillSummary(NoticeSummaryDTO& dto, const NoticeDO& notice)
    {
        dto.noticeId = notice.getNoticeId();
        dto.title = notice.getTitle();
        dto.publishTime = notice.getPublishTime();

        dto.noticeTypeId = notice.getNoticeTypeId();
        if (const auto author = notice.getAuthorPtr()) {
            dto.author = *author;
        }
    }

    NoticeDetailDTO::Wrapper makeDetail(const PtrNoticeDO& notice)
    {
        if (!notice) {
            return {};
        }

        auto detail = NoticeDetailDTO::createShared();
        fillSummary(*detail.get(), *notice);
        detail->contentText = notice->getContentText();
        if (const auto attachment = notice->getAttachmentPtr()) {
            detail->attachment = *attachment;
        }
        return detail;
    }

    void writeSingleRow(sql::Connection& connection, const char* sql, const SqlParams& params)
    {
        std::unique_ptr<sql::PreparedStatement> statement(connection.prepareStatement(sql));
        SQL_ARG_EXEC_3(params, statement);
        if (statement->executeUpdate() != 1) {
            throw std::runtime_error("Expected a single row to change when recording a notice view");
        }
    }

    // Keep a header value inside the column length so an over long value can not fail the write
    std::string truncate(const std::string& value, std::size_t limit)
    {
        return value.size() > limit ? value.substr(0, limit) : value;
    }

    void recordNoticeView(sql::Connection& connection, std::uint64_t noticeId,
        std::uint64_t readerId, bool alreadyViewed, const std::string& ip,
        const std::string& userAgent)
    {
        const std::string safeIp = truncate(ip.empty() ? std::string("unknown") : ip, 255);
        const std::string safeAgent = truncate(userAgent, 1000);

        if (alreadyViewed) {
            // A repeated view only refreshes the last access information
            SqlParams params;
            SQLPARAMS_PUSH(params, "s", std::string, safeIp);
            SQLPARAMS_PUSH(params, "s", std::string, safeAgent);
            SQLPARAMS_PUSH(params, "ull", uint64_t, noticeId);
            SQLPARAMS_PUSH(params, "ull", uint64_t, readerId);
            writeSingleRow(connection,
                "UPDATE t_notice_view_record SET page_view_count = COALESCE(page_view_count, 0) + 1,"
                " last_ip = ?, last_user_agent = ?, update_time = CURRENT_TIMESTAMP"
                " WHERE notice_id = ? AND employee_id = ?",
                params);
        }
        else {
            // The first view stores the first and the last access information
            SqlParams params;
            SQLPARAMS_PUSH(params, "ull", uint64_t, noticeId);
            SQLPARAMS_PUSH(params, "ull", uint64_t, readerId);
            SQLPARAMS_PUSH(params, "s", std::string, safeIp);
            SQLPARAMS_PUSH(params, "s", std::string, safeAgent);
            SQLPARAMS_PUSH(params, "s", std::string, safeIp);
            SQLPARAMS_PUSH(params, "s", std::string, safeAgent);
            writeSingleRow(connection,
                "INSERT INTO t_notice_view_record"
                " (notice_id, employee_id, page_view_count, first_ip, first_user_agent,"
                " last_ip, last_user_agent)"
                " VALUES (?, ?, 1, ?, ?, ?, ?)",
                params);
        }

        SqlParams totals;
        SQLPARAMS_PUSH(totals, "i", int32_t, alreadyViewed ? 0 : 1);
        SQLPARAMS_PUSH(totals, "ull", uint64_t, noticeId);
        writeSingleRow(connection,
            "UPDATE t_notice SET page_view_count = page_view_count + 1,"
            " user_view_count = user_view_count + ?, update_time = update_time WHERE notice_id = ?",
            totals);
    }
}

NoticePageDTO::Wrapper NoticeService::listNotices(
    const NoticeQuery::Wrapper& query, const PayloadDTO& payload)
{
    checkReader(payload);
    if (!query || query->noticePushType.getValue(0) != payload.getUserType()) {
        throw std::invalid_argument("Notice push type must match the reader");
    }

    const auto pageIndex = query->pageIndex.getValue(0);
    const auto pageSize = query->pageSize.getValue(0);
    if (pageIndex == 0 || pageSize == 0 ||
        pageIndex - 1 > (std::numeric_limits<std::uint64_t>::max)() / pageSize) {
        throw std::invalid_argument("Invalid notice pagination");
    }

    const auto employeeId = payload.getUserType() == 1 ? parseId(payload.getId()) : 0;
    NoticeDAO dao;
    const auto total = dao.count(query, payload, employeeId);
    if (total > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)())) {
        throw std::runtime_error("Notice count is outside the response field range");
    }

    auto page = NoticePageDTO::createShared();
    page->pageIndex = pageIndex;
    page->pageSize = pageSize;
    page->total = static_cast<std::int64_t>(total);
    page->calcPages();
    page->rows = oatpp::List<NoticeSummaryDTO::Wrapper>::createShared();

    const auto offset = (pageIndex - 1) * pageSize;
    if (offset >= total) {
        return page;
    }

    const auto rows = dao.selectWithPage(query, payload, employeeId, pageSize, offset);
    for (const auto& notice : rows) {
        auto summary = NoticeSummaryDTO::createShared();
        fillSummary(*summary.get(), *notice);
        page->addData(summary);
    }
    return page;
}

NoticeDetailDTO::Wrapper NoticeService::getNoticeDetail(
    uint64_t noticeId, const PayloadDTO& payload,
    const std::string& ip, const std::string& userAgent)
{
    checkReader(payload);
    const auto readerId = parseId(payload.getId());
    NoticeDAO dao;
    auto* connection = dao.getSqlSession()->getConnection();
    if (!connection) {
        throw std::runtime_error("Database connection is unavailable");
    }

    connection->setAutoCommit(false);
    try {
        // Lock the notice before checking for a first view and updating its totals.
        auto detail = makeDetail(dao.selectById(noticeId, payload, readerId, true));
        if (detail) {
            // The notice's fixed push type determines which reader ID the employee_id column holds.
            const bool alreadyViewed = dao.hasEmployeeView(noticeId, readerId);
            recordNoticeView(*connection, noticeId, readerId, alreadyViewed, ip, userAgent);
        }
        connection->commit();
        connection->setAutoCommit(true);
        return detail;
    }
    catch (...) {
        try {
            connection->rollback();
            connection->setAutoCommit(true);
        }
        catch (...) {
            // Discard a connection whose transaction state could not be restored.
            try {
                connection->close();
            }
            catch (...) {
            }
        }
        throw;
    }
}
