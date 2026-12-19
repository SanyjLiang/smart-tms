package com.zeroone.star.bizoffice.service.notice;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.bizoffice.entity.notice.NoticeDO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.notice.NoticeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.notice.NoticeDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.notice.NoticeVO;

/**
 * <p>
 * 描述：通知修改、删除服务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @author akbycnt
 * @version 1.0.0
 */
public interface INoticeService extends IService<NoticeDO> {

    /**
     * 发布通知/公告
     * @return 发布结果
     */
    JsonVO<String> publishNotice(NoticeAddDTO addDTO);

    /**
     * 分页查询通知/公告列表
     * @return 分页数据
     */
    JsonVO<PageDTO<NoticeVO>> queryNoticePage(NoticeQuery query);

    /**
     * 查询通知/公告详情
     *
     * @param noticeId 通知/公告ID
     * @return 详情数据
     */
    JsonVO<NoticeDetailVO> queryNoticeDetail(Long noticeId);

    /**
     * 删除通知/公告
     *
     * @param noticeId 通知/公告ID
     * @return JsonVO
     */
    JsonVO<?> deleteNotice(Long noticeId);

    /**
     * 修改通知/公告
     *
     * @param noticeUpdateDTO 通知/公告修改DTO
     * @return JsonVO
     */
    JsonVO<?> modifyNotice(NoticeUpdateDTO noticeUpdateDTO);
}
