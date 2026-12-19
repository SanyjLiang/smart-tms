package com.zeroone.star.project.j7.notify;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.notify.CreateMsgDTO;
import com.zeroone.star.project.dto.j7.notify.QueryMsgDTO;
import com.zeroone.star.project.dto.j7.notify.ReadMsgDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.notify.MsgVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;

/**
 * <p>
 * 描述：消息通知接口定义（对应版本计划脑图"通知消息-消息通知"4个接口）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Tag(name = "消息通知", description = "消息通知相关接口：消息列表查询、未读数量、消息已读、创建消息")
public interface NotifyApis {

    /**
     * 分页条件查询消息列表
     * POST /msg/page/query
     * 注意：首页图标点击获取消息和待办列表也是调用此接口，只显示状态未读的最近几条消息
     *
     * @param query 查询条件
     * @return 分页消息列表
     */
    @Operation(summary = "获取消息列表（条件、分页）", description = "首页图标点击获取消息和待办列表也调用此接口")
    JsonVO<PageDTO<MsgVO>> queryMsgList(QueryMsgDTO query);

    /**
     * 获取未读消息数量
     * GET /msg/unread/count
     *
     * @return 未读消息数量
     */
    @Operation(summary = "获取未读消息数量")
    JsonVO<Long> getUnreadCount();

    /**
     * 标记消息已读
     * POST /msg/read
     * 注意：更新消息状态为已读，以及更新消息阅读时间
     *
     * @param dto 标记已读对象
     * @return 操作结果
     */
    @Operation(summary = "消息已读", description = "更新消息状态为已读，以及更新消息阅读时间")
    JsonVO<String> readMsg(ReadMsgDTO dto);

    /**
     * 创建消息
     * POST /msg/create
     * 注意：此接口在各个业务流程节点中调用，根据业务创建不同类型的消息
     *
     * @param dto 创建消息对象
     * @return 新消息id
     */
    @Operation(summary = "创建消息", description = "在各个业务流程节点中调用，根据业务创建不同类型的消息")
    JsonVO<Long> createMsg(CreateMsgDTO dto);
}
