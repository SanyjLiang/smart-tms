package com.zeroone.star.project.j7.notify;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j7.notify.NoticeQuery;
import com.zeroone.star.project.query.j7.notify.NoticeViewRecordQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.notify.NoticeDetailVO;
import com.zeroone.star.project.vo.j7.notify.NoticeViewRecordVO;
import com.zeroone.star.project.vo.j7.notify.NoticeVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;

/**
 * <p>
 * 描述：通知公告接口定义（对应版本计划脑图"通知消息-通知公告"4个接口）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Tag(name = "通知公告", description = "通知公告相关接口：列表查询、详情、阅读记录、阅读")
public interface NoticeApis {

    /**
     * 分页条件查询通知/公告列表
     * POST /notice/page/query
     * 注意：列表中每条数据只包含关键数据，完整数据通过查询详情接口获取；首页的通知和公告数据也来源此接口
     * @param query 查询条件
     * @return 通知/公告分页数据（关键数据）
     */
    @Operation(summary = "获取通知/公告列表（条件、分页）", description = "列表中每条数据只包含关键数据，首页的通知和公告数据也来源此接口")
    JsonVO<PageDTO<NoticeVO>> queryNoticeList(NoticeQuery query);

    /**
     * 获取通知/公告详情
     * GET /notice/detail/{noticeId}
     * 注意：修改或查看详情的时候用于填充表单内容
     * @param noticeId 通知公告id
     * @return 通知/公告完整数据
     */
    @Operation(summary = "获取通知/公告详情", description = "修改或查看详情的时候用于填充表单内容")
    JsonVO<NoticeDetailVO> getNoticeDetail(@Parameter(description = "通知公告id") Long noticeId);

    /**
     * 分页条件查询通知/公告阅读记录列表
     * POST /notice/view-record/page/query
     * @param query 查询条件
     * @return 阅读记录分页数据
     */
    @Operation(summary = "获取通知/公告阅读记录列表（条件、分页）")
    JsonVO<PageDTO<NoticeViewRecordVO>> queryViewRecordList(NoticeViewRecordQuery query);

    /**
     * 阅读通知/公告
     * GET /notice/read/{noticeId}
     * 注意：打开通知或公告后，将其标记为已读，每次访问会更新阅读次数
     * @param noticeId 通知公告id
     * @return 阅读（标记已读）后的通知/公告详情
     */
    @Operation(summary = "阅读通知/公告", description = "打开通知或公告后，将其标记为已读，每次访问会更新阅读次数")
    JsonVO<NoticeDetailVO> readNotice(@Parameter(description = "通知公告id") Long noticeId);
}
