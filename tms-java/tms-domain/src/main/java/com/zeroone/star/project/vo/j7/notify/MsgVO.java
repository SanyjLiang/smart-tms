package com.zeroone.star.project.vo.j7.notify;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 消息展示对象
 */
@Data
@Schema(description = "消息展示对象")
public class MsgVO {

    @Schema(description = "消息id")
    private Long msgId;

    @Schema(description = "消息类型 100审批 200货主 300司机 400挂车 500车辆 600订单 700合同 800应收账款")
    private Integer msgType;

    @Schema(description = "消息子类型 消息主类型x10之后顺延，例如：审批1000 货主2000 司机3000")
    private Integer msgSubType;

    @Schema(description = "是否已读 0未读 1已读")
    private Integer readFlag;

    @Schema(description = "标题")
    private String title;

    @Schema(description = "内容")
    private String content;
}
