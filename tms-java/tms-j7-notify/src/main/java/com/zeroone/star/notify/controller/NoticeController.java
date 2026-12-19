package com.zeroone.star.notify.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.j7.notify.NoticeApis;
import com.zeroone.star.project.query.j7.notify.NoticeQuery;
import com.zeroone.star.project.query.j7.notify.NoticeViewRecordQuery;
import com.zeroone.star.notify.service.NoticeService;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.notify.NoticeDetailVO;
import com.zeroone.star.project.vo.j7.notify.NoticeViewRecordVO;
import com.zeroone.star.project.vo.j7.notify.NoticeVO;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：通知公告控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Drums小白
 * @version 1.0.0
 */
@RestController
@RequestMapping("/notice")
public class NoticeController implements NoticeApis {

    @Resource
    private NoticeService noticeService;

    @Override
    @PostMapping("/page/query")
    public JsonVO<PageDTO<NoticeVO>> queryNoticeList(@RequestBody NoticeQuery query) {
        return JsonVO.success(noticeService.queryNoticeList(query));
    }

    @Override
    @GetMapping("/detail/{noticeId}")
    public JsonVO<NoticeDetailVO> getNoticeDetail(@PathVariable Long noticeId) {
        return JsonVO.success(noticeService.getNoticeDetail(noticeId));
    }

    @Override
    @PostMapping("/view-record/page/query")
    public JsonVO<PageDTO<NoticeViewRecordVO>> queryViewRecordList(@RequestBody NoticeViewRecordQuery query) {
        return JsonVO.success(noticeService.queryViewRecordList(query));
    }

    @Override
    @GetMapping("/read/{noticeId}")
    public JsonVO<NoticeDetailVO> readNotice(@PathVariable Long noticeId) {
        return JsonVO.success(noticeService.readNotice(noticeId));
    }
}
