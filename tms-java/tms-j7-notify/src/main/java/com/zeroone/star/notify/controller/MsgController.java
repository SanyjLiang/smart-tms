package com.zeroone.star.notify.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.notify.CreateMsgDTO;
import com.zeroone.star.project.dto.j7.notify.QueryMsgDTO;
import com.zeroone.star.project.dto.j7.notify.ReadMsgDTO;
import com.zeroone.star.project.j7.notify.NotifyApis;
import com.zeroone.star.notify.service.MsgService;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.notify.MsgVO;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：消息通知控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Drums小白
 * @version 1.0.0
 */
@RestController
@RequestMapping("/msg")
public class MsgController implements NotifyApis {

    @Resource
    private MsgService msgService;

    @Override
    @PostMapping("/page/query")
    public JsonVO<PageDTO<MsgVO>> queryMsgList(@RequestBody QueryMsgDTO query) {
        return JsonVO.success(msgService.queryMsgList(query));
    }

    @Override
    @GetMapping("/unread/count")
    public JsonVO<Long> getUnreadCount() {
        return JsonVO.success(msgService.getUnreadCount());
    }

    @Override
    @PostMapping("/read")
    public JsonVO<String> readMsg(@RequestBody ReadMsgDTO dto) {
        msgService.readMsg(dto);
        return JsonVO.success("已读");
    }

    @Override
    @PostMapping("/create")
    public JsonVO<Long> createMsg(@RequestBody CreateMsgDTO dto) {
        return JsonVO.success(msgService.createMsg(dto));
    }
}
