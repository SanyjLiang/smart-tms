package com.zeroone.star.project.dto.j7.notify;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;

/**
 * <p>
 * 描述：创建消息数据对象（创建消息接口入参，由各业务流程节点调用）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@Schema(description = "创建消息数据对象")
public class MsgDTO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "企业id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long enterpriseId;

    @Schema(description = "消息类型（100审批 200货主 300司机 400挂车 500车辆 600订单 700合同 800应收账款）",
            example = "100", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer msgType;

    @Schema(description = "消息子类型（主类型x10之后顺延，如审批开始1000）",
            example = "1000", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer msgSubType;

    @Schema(description = "接收者类型（1后管 2货主 3司机）", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer receiverType;

    @Schema(description = "接收者id", example = "1001", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long receiverId;

    @Schema(description = "相关数据id（如运单id、费用id等）", example = "20261121001")
    private String dataId;

    @Schema(description = "消息标题", example = "运单审批开始", requiredMode = Schema.RequiredMode.REQUIRED)
    private String title;

    @Schema(description = "消息内容", example = "运单 WL20261121001 已进入审批流程，请及时处理",
            requiredMode = Schema.RequiredMode.REQUIRED)
    private String content;
}
