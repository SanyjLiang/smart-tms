package com.zeroone.star.notify.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.notify.CreateMsgDTO;
import com.zeroone.star.project.dto.j7.notify.QueryMsgDTO;
import com.zeroone.star.project.dto.j7.notify.ReadMsgDTO;
import com.zeroone.star.project.vo.j7.notify.MsgVO;

/**
 * <p>
 * 描述：消息通知服务接口（对应版本计划脑图"通知消息-消息通知"）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Drums小白
 * @version 1.0.0
 */
public interface MsgService {

    /**
     * 分页条件查询当前用户的消息列表
     * 首页图标点击获取消息和待办列表也调用此接口，只显示状态未读的最近几条消息
     *
     * @param query 查询条件（关键词、消息类型、子类型、已读状态 + 分页）
     * @return 消息分页数据
     */
    PageDTO<MsgVO> queryMsgList(QueryMsgDTO query);

    /**
     * 获取当前用户的未读消息数量
     *
     * @return 未读消息数量
     */
    Long getUnreadCount();

    /**
     * 标记消息已读，并更新消息阅读时间
     *
     * @param dto 标记已读对象
     * @return 被标记的消息id
     */
    Long readMsg(ReadMsgDTO dto);

    /**
     * 创建消息，此接口在各个业务流程节点中调用，根据业务创建不同类型的消息
     *
     * @param dto 创建消息对象
     * @return 新创建消息的主键
     */
    Long createMsg(CreateMsgDTO dto);
}
