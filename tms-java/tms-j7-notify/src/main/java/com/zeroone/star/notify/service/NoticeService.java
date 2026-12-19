package com.zeroone.star.notify.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j7.notify.NoticeQuery;
import com.zeroone.star.project.query.j7.notify.NoticeViewRecordQuery;
import com.zeroone.star.project.vo.j7.notify.NoticeDetailVO;
import com.zeroone.star.project.vo.j7.notify.NoticeViewRecordVO;
import com.zeroone.star.project.vo.j7.notify.NoticeVO;

/**
 * <p>
 * 描述：通知公告服务接口（对应版本计划脑图"通知消息-通知公告"）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Drums小白
 * @version 1.0.0
 */
public interface NoticeService {

    /**
     * 分页条件查询通知/公告列表（关键数据）
     * 首页的通知和公告数据也来源此接口
     *
     * @param query 查询条件 + 分页
     * @return 通知/公告分页数据
     */
    PageDTO<NoticeVO> queryNoticeList(NoticeQuery query);

    /**
     * 获取通知/公告详情（含可见范围），修改或查看详情时用于填充表单内容
     *
     * @param noticeId 通知公告id
     * @return 通知/公告完整数据
     */
    NoticeDetailVO getNoticeDetail(Long noticeId);

    /**
     * 分页条件查询通知/公告阅读记录列表
     *
     * @param query 查询条件 + 分页
     * @return 阅读记录分页数据
     */
    PageDTO<NoticeViewRecordVO> queryViewRecordList(NoticeViewRecordQuery query);

    /**
     * 阅读通知/公告：标记已读（新增或累计阅读记录），并更新公告阅读次数，返回最新详情
     *
     * @param noticeId 通知公告id
     * @return 阅读后的通知/公告详情
     */
    NoticeDetailVO readNotice(Long noticeId);
}
