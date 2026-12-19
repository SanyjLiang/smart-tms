#include "stdafx.h"
#include"noticeDAO.h"
#include"noticeMapper.h"

// 公告列表查询的公共过滤条件：端类型、企业、未删除、已到发布时间、可见范围，
// 末尾两个为可选条件（公告类型、标题模糊），未传时分别用 0 和空串表示不过滤。
static const char* const NOTICE_LIST_WHERE =
	"WHERE TN.notice_push_type=? AND "
	"TN.enterprise_id=? AND "
	"TN.deleted_flag=0 AND "
	"NOW()>=TN.publish_time AND "
	"(TN.all_visible_flag=1 OR EXISTS (SELECT 1 FROM t_notice_visible_range AS TNVR "
	"WHERE TNVR.notice_id=TN.notice_id AND TNVR.data_type=? AND TNVR.data_id=?)) "
	"AND (IFNULL(?,0)=0 OR TN.notice_type_id=?) "
	"AND (IFNULL(?,'')='' OR TN.title LIKE CONCAT('%',?,'%'))";

// 统计数据条数
uint64_t noticeDAO::count(const noticePageQuery::Wrapper& query, const PayloadDTO& payload) {
	const std::string sql = std::string("SELECT COUNT(*) FROM t_notice AS TN ") + NOTICE_LIST_WHERE + ";";
	// 可选条件：公告类型未传按 0，标题未传按空串
	const uint64_t typeId = query->noticeTypeId ? *(query->noticeTypeId) : 0;
	const std::string title = query->title ? std::string(query->title->c_str()) : std::string();
	try {
		return sqlSession->executeQueryNumerical(sql, "%i%ll%i%ll%ull%ull%s%s",
			*(query->noticePushType),
			payload.getEnterpriseId(),
			payload.getUserType(),
			std::stoll(payload.getId()),
			typeId,
			typeId,
			title,
			title
		);
	}
	catch (const std::exception& e) {
		cerr << e.what() << endl;
	}
	return 0;
}

// 分页查询数据
std::list<NoticeDO> noticeDAO::selectWithPage(const noticePageQuery::Wrapper& query, const PayloadDTO& payload) {
	const std::string sql = std::string("SELECT TN.notice_id,TN.title,TN.publish_time,TN.notice_type_id,TN.author "
		"FROM t_notice AS TN ") + NOTICE_LIST_WHERE +
		" ORDER BY TN.publish_time DESC "
		"LIMIT ? OFFSET ?;";
	// 可选条件：公告类型未传按 0，标题未传按空串
	const uint64_t typeId = query->noticeTypeId ? *(query->noticeTypeId) : 0;
	const std::string title = query->title ? std::string(query->title->c_str()) : std::string();
	try {
		// LIMIT = 每页条数，OFFSET = 跳过多少条
		const uint64_t pageIndex = *(query->pageIndex);
		const uint64_t pageSize = *(query->pageSize);
		const uint64_t offset = (pageIndex > 0 ? pageIndex - 1 : 0) * pageSize;
		return sqlSession->executeQuery<NoticeDO>(sql, noticeListMapper(), "%i%ll%i%ll%ull%ull%s%s%ull%ull",
			*(query->noticePushType),
			payload.getEnterpriseId(),
			payload.getUserType(),
			std::stoll(payload.getId()),
			typeId,
			typeId,
			title,
			title,
			pageSize,
			offset
		);
	}
	catch (const std::exception& e) {
		cerr << e.what() << endl;
	}
	return {};
}

// 通过ID查询数据
PtrNoticeDO noticeDAO::selectById(const noticeQuery::Wrapper& query, const PayloadDTO& payload, const std::string& clientIp, const std::string& userAgent) {
	const string sql = "SELECT notice_id,title,publish_time,content_text,author,notice_type_id,attachment "
		"FROM t_notice AS TN WHERE notice_id=? AND "
		"enterprise_id=? AND "
		"deleted_flag=0 AND "
		"(all_visible_flag=1 OR "
		"EXISTS(SELECT 1 FROM t_notice_visible_range AS TNVR "
		"WHERE TN.notice_id=TNVR.notice_id AND TNVR.data_type=? AND TNVR.data_id=?));";
	try {
		const int64_t employee_id = std::stoll(payload.getId());
		auto res= sqlSession->executeQueryOne<PtrNoticeDO>(sql, PtrnoticeMapper(), "%ll%ll%i%ll",
			*(query->noticeId),
			payload.getEnterpriseId(),
			payload.getUserType(),
			employee_id
		);
		if (res) {
			addViewRecord(query, payload, clientIp, userAgent);
		}
		return res;
	}
	catch (const std::exception& e) {
		cerr << e.what() << endl;
	}
	return {};
}

//写入浏览记录
void noticeDAO::addViewRecord(const noticeQuery::Wrapper& query, const PayloadDTO& payload, const std::string& clientIp, const std::string& userAgent) {
	//如果是第一次浏览则插入，不是则修改
	const string sql1 = "INSERT INTO t_notice_view_record"
		"(notice_id, employee_id, page_view_count, first_ip, first_user_agent, last_ip, last_user_agent)"
		"VALUES(?,?,1,?,?,?,?) "
		"ON DUPLICATE KEY UPDATE page_view_count=page_view_count+1,last_ip=VALUES(last_ip),last_user_agent=VALUES(last_user_agent);";
	//pv
	const string sql2 = "UPDATE t_notice SET page_view_count=page_view_count+1 WHERE notice_id=?";
	//uv
	const string sql3 = "UPDATE t_notice SET user_view_count=user_view_count+1 WHERE notice_id=?;";
	try {
		const int64_t notice_id = *(query->noticeId);
		const int64_t employee_id = std::stoll(payload.getId());
		sqlSession->beginTransaction();
		//返回值为1则新增一行 
		// 2则更新数据 
		// 0则SQL执行失败
		int affected=sqlSession->executeUpdate(sql1, "%ll%ll%s%s%s%s", notice_id, employee_id, clientIp, userAgent, clientIp, userAgent);
		if (affected <= 0) {
			//回滚事务
			sqlSession->rollbackTransaction();
			return;
		}
		if (sqlSession->executeUpdate(sql2, "%ll", notice_id) <= 0) {
			//回滚事务
			sqlSession->rollbackTransaction();
			return;
		}
		//sql1新插入了一条数据 
		if (affected == 1) {
			if(sqlSession->executeUpdate(sql3, "%ll", notice_id) <= 0){
				//回滚事务
				sqlSession->rollbackTransaction();
				return;
			}
		}
		sqlSession->commitTransaction();
	}
	catch (const std::exception& e) {
		//回滚事务
		sqlSession->rollbackTransaction();
		cerr << e.what() << endl;
	}
}