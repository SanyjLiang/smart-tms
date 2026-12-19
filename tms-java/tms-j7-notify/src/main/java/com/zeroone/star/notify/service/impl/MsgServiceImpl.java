package com.zeroone.star.notify.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.notify.CreateMsgDTO;
import com.zeroone.star.project.dto.j7.notify.QueryMsgDTO;
import com.zeroone.star.project.dto.j7.notify.ReadMsgDTO;
import com.zeroone.star.notify.entity.Msg;
import com.zeroone.star.notify.mapper.MsgMapper;
import com.zeroone.star.notify.service.MsgService;
import com.zeroone.star.project.vo.j7.notify.MsgVO;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 描述：消息通知服务实现
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Drums小白
 * @version 1.0.0
 */
@Service
public class MsgServiceImpl implements MsgService {

    /**
     * 接收者类型：1后管
     */
    private static final Integer RECEIVER_TYPE_BACKSTAGE = 1;

    @Resource
    private MsgMapper msgMapper;

    @Resource
    private UserHolder userHolder;

    @Override
    public PageDTO<MsgVO> queryMsgList(QueryMsgDTO query) {
        long pageIndex = query.getPageIndex() <= 0 ? 1 : query.getPageIndex();
        long pageSize = query.getPageSize() <= 0 ? 10 : query.getPageSize();

        LambdaQueryWrapper<Msg> wrapper = new LambdaQueryWrapper<>();
        // 有登录用户时只查发给自己的消息；未登录（本地直连调试）不按接收者过滤
        Long receiverId = currentUserId();
        if (receiverId != null) {
            wrapper.eq(Msg::getReceiverId, receiverId);
            wrapper.eq(Msg::getReceiverType, RECEIVER_TYPE_BACKSTAGE);
        }
        if (StringUtils.hasText(query.getKeyword())) {
            String kw = query.getKeyword().strip();
            wrapper.and(w -> w.like(Msg::getTitle, kw).or().like(Msg::getContent, kw));
        }
        if (query.getMsgType() != null) {
            wrapper.eq(Msg::getMsgType, query.getMsgType());
        }
        if (query.getMsgSubType() != null) {
            wrapper.eq(Msg::getMsgSubType, query.getMsgSubType());
        }
        if (query.getReadFlag() != null) {
            wrapper.eq(Msg::getReadFlag, query.getReadFlag() == 1);
        }
        wrapper.orderByDesc(Msg::getCreateTime).orderByDesc(Msg::getMsgId);

        Page<Msg> page = msgMapper.selectPage(new Page<>(pageIndex, pageSize), wrapper);
        List<MsgVO> rows = page.getRecords().stream().map(MsgServiceImpl::toVO).toList();
        Page<MsgVO> voPage = new Page<>(pageIndex, pageSize, page.getTotal());
        voPage.setRecords(rows);
        return PageDTO.create(voPage);
    }

    @Override
    public Long getUnreadCount() {
        LambdaQueryWrapper<Msg> wrapper = new LambdaQueryWrapper<>();
        Long receiverId = currentUserId();
        if (receiverId != null) {
            wrapper.eq(Msg::getReceiverId, receiverId);
            wrapper.eq(Msg::getReceiverType, RECEIVER_TYPE_BACKSTAGE);
        }
        wrapper.eq(Msg::getReadFlag, Boolean.FALSE);
        return msgMapper.selectCount(wrapper);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long readMsg(ReadMsgDTO dto) {
        Msg msg = msgMapper.selectById(dto.getMsgId());
        if (msg == null) {
            throw new IllegalArgumentException("消息不存在");
        }
        msgMapper.update(null, new LambdaUpdateWrapper<Msg>()
                .eq(Msg::getMsgId, dto.getMsgId())
                .set(Msg::getReadFlag, Boolean.TRUE)
                .set(Msg::getReadTime, LocalDateTime.now())
                .set(Msg::getUpdateTime, LocalDateTime.now()));
        return dto.getMsgId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long createMsg(CreateMsgDTO dto) {
        Msg msg = new Msg();
        // t_msg 主键为 INPUT 类型，各业务流程节点调用时由服务端生成雪花ID
        msg.setMsgId(IdWorker.getId());
        msg.setEnterpriseId(dto.getEnterpriseId());
        msg.setMsgType(dto.getMsgType());
        msg.setMsgSubType(dto.getMsgSubType());
        msg.setReceiverType(dto.getReceiverType());
        msg.setReceiverId(dto.getReceiverId());
        msg.setDataId(dto.getDataId());
        msg.setTitle(dto.getTitle());
        msg.setContent(dto.getContent());
        msg.setReadFlag(Boolean.FALSE);
        LocalDateTime now = LocalDateTime.now();
        msg.setCreateTime(now);
        msg.setUpdateTime(now);
        msgMapper.insert(msg);
        return msg.getMsgId();
    }

    /**
     * 获取当前登录用户id（作为消息接收者），未登录返回 null
     */
    private Long currentUserId() {
        try {
            UserDTO user = userHolder.getCurrentUser();
            if (user == null || user.getId() == null) {
                return null;
            }
            return Long.parseLong(user.getId());
        } catch (Exception e) {
            // 无请求上下文或JWT组件未配置时不按接收者过滤
            return null;
        }
    }

    private static MsgVO toVO(Msg msg) {
        MsgVO vo = new MsgVO();
        vo.setMsgId(msg.getMsgId());
        vo.setMsgType(msg.getMsgType());
        vo.setMsgSubType(msg.getMsgSubType());
        vo.setReadFlag(Boolean.TRUE.equals(msg.getReadFlag()) ? 1 : 0);
        vo.setTitle(msg.getTitle());
        vo.setContent(msg.getContent());
        return vo;
    }
}
