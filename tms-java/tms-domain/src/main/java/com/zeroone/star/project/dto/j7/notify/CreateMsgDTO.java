package com.zeroone.star.project.dto.j7.notify;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

/**
 * 创建消息对象
 */
@Data
@Schema(description = "创建消息对象")
public class CreateMsgDTO {

    @NotNull(message = "企业id不能为空")
    @Schema(description = "企业id")
    private Long enterpriseId;

    @NotNull(message = "消息类型不能为空")
    @Schema(description = "消息类型 100审批 200货主 300司机 400挂车 500车辆 600订单 700合同 800应收账款")
    private Integer msgType;

    @NotNull(message = "消息子类型不能为空")
    @Schema(description = "消息子类型 消息主类型x10之后顺延，例如：审批1000 货主2000 司机3000")
    private Integer msgSubType;

    @NotNull(message = "接收者类型不能为空")
    @Schema(description = "接收者类型 1后管 2货主 3司机")
    private Integer receiverType;

    @NotNull(message = "接收者id不能为空")
    @Schema(description = "接收者id")
    private Long receiverId;

    @Schema(description = "相关数据id")
    private String dataId;

    @NotBlank(message = "标题不能为空")
    @Schema(description = "标题")
    private String title;

    @NotBlank(message = "内容不能为空")
    @Schema(description = "内容")
    private String content;
}
