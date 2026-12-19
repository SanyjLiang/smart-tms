package com.zeroone.star.project.j4.bizoffice.notice;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.notice.NoticeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.notice.NoticeDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.notice.NoticeVO;
import jakarta.validation.constraints.NotNull;

/**
 * <p>
 * 描述：通知公告接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author akbycnt
 * @author tsubaking
 * @version 1.0.0
 */
public interface NoticeApis {

    /**
     * 接口功能：发布通知/公告
     * <p>填写标题、分类、文号、作者、来源、正文与附件；推送类型 1 平台推送、2 司机推送（不传默认 1）；
     * 支持按可见范围推送（allVisibleFlag 为 true 时全部可见），支持定时发布（到发布时间后才对外可见）</p>
     * 典型的分层配合：入参 NoticeAddDTO（标题、分类、正文、附件等），返回 JsonVO 包装的发布结果
     * @param addDTO 新增通知公告数据
     * @return 发布结果，成功时返回提示信息
     */
    JsonVO<String> addNotice(NoticeAddDTO addDTO);

    /**
     * 接口功能：获取通知/公告列表（条件+分页）
     * <p>按关键字（标题/作者/来源）、分类、推送类型、文号、创建人、创建时间区间、发布时间区间分页查询；
     * 时间参数格式 yyyy-MM-dd HH:mm:ss</p>
     * <p>删除状态：不传 isDeleted 时不加删除条件，返回全部（含已删除）；isDeleted=0 只返回未删除，
     * isDeleted=1 只返回已删除；列表行通过 isDeleted 字段标识删除状态（0 未删除、1 已删除）</p>
     * 典型的分层配合：入参 NoticeQuery（分页参数 + 分类/关键字/时间条件），返回 JsonVO 包装的 PageDTO&lt;NoticeVO&gt;
     * @param query 查询条件（NoticeQuery，含 pageIndex/pageSize 及筛选字段）
     * @return 查询结果，data 为 PageDTO&lt;NoticeVO&gt; 分页数据
     */
    JsonVO<PageDTO<NoticeVO>> queryNotice(NoticeQuery query);

    /**
     * 接口功能：获取通知/公告详情
     * <p>按通知公告ID查询，返回标题、分类、推送类型、正文（纯文本与 HTML）、附件、作者来源及发布时间，
     * 用于详情页展示与修改回显</p>
     * <p>可见范围：allVisibleFlag 为 false 时返回 visibleRangeList，其中 dataName 为员工或部门名称，
     * 供详情页直接展示；附件以文件地址（key）数组 attachment 返回</p>
     * 典型的分层配合：入参 noticeId，返回 JsonVO 包装的 NoticeDetailVO
     * @param noticeId 通知公告Id
     * @return 详情数据，data 为 NoticeDetailVO
     */
    JsonVO<NoticeDetailVO> queryNoticeDetail(Long noticeId);

    /**
     * 修改通知/公告
     * <p>按通知公告ID修改内容，字段语义与发布一致；已发布的公告修改后按新的发布时间对外展示</p>
     * @param noticeUpdateDTO 通知/公告修改DTO
     * @return JsonVO 修改结果(data为空)
     */
    JsonVO<?> modifyNotice(NoticeUpdateDTO noticeUpdateDTO);

    /**
     * 删除通知/公告
     * <p>按通知公告ID逻辑删除（仅置删除标记，记录保留）。删除后不传 isDeleted 时列表仍会返回该记录，
     * 传 isDeleted=0 即可过滤掉已删除的公告；详情接口查不到已删除的记录。</p>
     * @param noticeId 通知/公告ID
     * @return JsonVO 删除结果(data为空)
     */
    JsonVO<?> deleteNotice(@NotNull(message = "通知/公告ID不能为空") Long noticeId);
}
