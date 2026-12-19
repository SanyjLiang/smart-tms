package com.zeroone.star.bizoffice;

import cn.hutool.json.JSONUtil;
import com.zeroone.star.bizoffice.service.notice.INoticeService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeUpdateDTO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeVisibleRangeDTO;
import com.zeroone.star.project.query.j4.bizoffice.notice.NoticeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.notice.NoticeDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.notice.NoticeVO;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.transaction.annotation.Transactional;

import java.time.LocalDateTime;
import java.util.List;
import java.util.Map;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：通知公告服务测试（发布、分页、详情、修改、删除）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
class NoticeTest extends AbstractBizofficeTest {

    @Resource
    INoticeService noticeService;

    @Test
    @Transactional
    void testPublishNotice() {
        NoticeAddDTO dto = new NoticeAddDTO();
        dto.setTitle("测试公告");
        dto.setNoticeTypeId(1L);
        dto.setAllVisibleFlag(Boolean.FALSE);
        dto.setScheduledPublishFlag(Boolean.FALSE);
        dto.setPublishTime(LocalDateTime.now());
        dto.setContentHtml("<p>第一段</p><p>第二段</p>");
        dto.setAttachment(List.of("a.png", "b.png"));
        dto.setAuthor("张三");
        dto.setSource("运单系统");
        dto.setDocumentNumber("DOC-001");
        dto.setVisibleRangeList(List.of(visibleRange(1, BASE_ID + 110), visibleRange(2, BASE_ID + 111)));

        JsonVO<String> result = noticeService.publishNotice(dto);
        System.out.println("发布结果 = " + JSONUtil.toJsonStr(result));
        assertEquals(200, result.getCode().intValue());

        Map<String, Object> row = jdbc.queryForMap("""
                SELECT notice_id, attachment, content_text, enterprise_id, deleted_flag
                FROM t_notice WHERE document_number = ?
                """, "DOC-001");
        System.out.println("入库的通知 = " + row);
        assertEquals("a.png,b.png", row.get("attachment"), "附件数组应拼成逗号串");
        assertTrue(String.valueOf(row.get("content_text")).contains("第一段"), "纯文本应由HTML提取");
        assertEquals(1, ((Number) row.get("enterprise_id")).longValue());

        Long noticeId = ((Number) row.get("notice_id")).longValue();
        Integer rangeCount = jdbc.queryForObject(
                "SELECT COUNT(*) FROM t_notice_visible_range WHERE notice_id = ?", Integer.class, noticeId);
        assertEquals(2, rangeCount.intValue(), "部分可见时应写入可见范围");
    }

    @Test
    void testPublishNoticeValidation() {
        NoticeAddDTO partialWithoutRange = new NoticeAddDTO();
        partialWithoutRange.setTitle("部分可见但没给范围");
        partialWithoutRange.setAllVisibleFlag(Boolean.FALSE);
        JsonVO<String> first = noticeService.publishNotice(partialWithoutRange);
        System.out.println("缺可见范围返回 = " + JSONUtil.toJsonStr(first));
        assertEquals(9995, first.getCode().intValue());

        NoticeAddDTO scheduledInPast = new NoticeAddDTO();
        scheduledInPast.setTitle("定时发布时间非法");
        scheduledInPast.setAllVisibleFlag(Boolean.TRUE);
        scheduledInPast.setScheduledPublishFlag(Boolean.TRUE);
        scheduledInPast.setPublishTime(LocalDateTime.now().minusHours(1));
        JsonVO<String> second = noticeService.publishNotice(scheduledInPast);
        System.out.println("发布时间非法返回 = " + JSONUtil.toJsonStr(second));
        assertEquals(9995, second.getCode().intValue());
    }

    @Test
    @Transactional
    void testQueryNoticePage() {
        insertNotice(BASE_ID + 112, "公告甲", 1);
        insertNotice(BASE_ID + 113, "公告乙", 1);

        NoticeQuery query = new NoticeQuery();
        query.setIsDeleted(0);
        JsonVO<PageDTO<NoticeVO>> result = noticeService.queryNoticePage(query);
        System.out.println(JSONUtil.toJsonPrettyStr(result.getData()));
        assertTrue(result.getData().getTotal() >= 2);

        NoticeQuery keyword = new NoticeQuery();
        keyword.setIsDeleted(0);
        keyword.setKeywords("公告甲");
        assertEquals(1, noticeService.queryNoticePage(keyword).getData().getTotal());
    }

    @Test
    @Transactional
    void testQueryNoticeDetail() {
        insertNotice(BASE_ID + 114, "公告详情", 0);
        jdbc.update("INSERT INTO t_notice_visible_range (notice_id, data_type, data_id) VALUES (?, ?, ?), (?, ?, ?)",
                BASE_ID + 114, 1, BASE_ID + 115, BASE_ID + 114, 2, BASE_ID + 116);

        JsonVO<NoticeDetailVO> result = noticeService.queryNoticeDetail(BASE_ID + 114);
        System.out.println(JSONUtil.toJsonPrettyStr(result.getData()));
        assertEquals(200, result.getCode().intValue());
        assertNotNull(result.getData());
        assertEquals("公告详情", result.getData().getTitle());
        assertEquals(2, result.getData().getVisibleRangeList().size());

        JsonVO<NoticeDetailVO> missing = noticeService.queryNoticeDetail(BASE_ID + 199);
        System.out.println("不存在的公告返回 = " + JSONUtil.toJsonStr(missing));
        assertEquals(9995, missing.getCode().intValue());
    }

    @Test
    @Transactional
    void testModifyNotice() {
        insertNotice(BASE_ID + 117, "改前标题", 1);

        NoticeUpdateDTO dto = new NoticeUpdateDTO();
        dto.setNoticeId(BASE_ID + 117);
        dto.setTitle("改后标题");
        dto.setNoticeTypeId(1L);
        dto.setAllVisibleFlag(Boolean.TRUE);
        dto.setScheduledPublishFlag(Boolean.FALSE);
        dto.setPublishTime(LocalDateTime.now());
        dto.setContentHtml("<p>改后正文</p>");
        dto.setAttachment(List.of());
        dto.setAuthor("李四");
        dto.setSource("运单系统");
        dto.setDocumentNumber("DOC-002");

        JsonVO<?> result = noticeService.modifyNotice(dto);
        System.out.println("修改结果 = " + JSONUtil.toJsonStr(result));

        Map<String, Object> row = jdbc.queryForMap("""
                SELECT title, attachment, content_text FROM t_notice WHERE notice_id = ?
                """, BASE_ID + 117);
        System.out.println("修改后的通知 = " + row);
        assertEquals("改后标题", row.get("title"));
        assertEquals("", row.get("attachment"), "传空数组应清空附件");
    }

    @Test
    @Transactional
    void testDeleteNotice() {
        insertNotice(BASE_ID + 118, "待删除公告", 1);

        JsonVO<?> result = noticeService.deleteNotice(BASE_ID + 118);
        System.out.println("删除结果 = " + JSONUtil.toJsonStr(result));
        assertEquals(200, result.getCode().intValue());

        Boolean deleted = jdbc.queryForObject(
                "SELECT deleted_flag FROM t_notice WHERE notice_id = ?", Boolean.class, BASE_ID + 118);
        assertEquals(Boolean.TRUE, deleted, "应是逻辑删除");
    }

    private NoticeVisibleRangeDTO visibleRange(int dataType, long dataId) {
        NoticeVisibleRangeDTO range = new NoticeVisibleRangeDTO();
        range.setDataType(dataType);
        range.setDataId(dataId);
        range.setDataName("范围" + dataId);
        return range;
    }

    private void insertNotice(long noticeId, String title, int allVisible) {
        jdbc.update("""
                INSERT INTO t_notice (notice_id, notice_type_id, enterprise_id, title, all_visible_flag,
                                      scheduled_publish_flag, publish_time, content_text, content_html,
                                      attachment, source, author, document_number, create_user_id, deleted_flag)
                VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
                """, noticeId, 1, 1, title, allVisible, 0, LocalDateTime.now().minusMinutes(1),
                title, "<p>" + title + "</p>", "a.png", "运单系统", "测试用户",
                "DOC-" + noticeId, BASE_ID, 0);
    }
}
