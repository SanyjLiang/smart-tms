package com.zeroone.star.project.query.j7.notify;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：消息列表查询对象（条件、分页）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "消息列表查询对象")
public class MsgQuery extends PageQuery {

    private static final long serialVersionUID = 1L;

    @Schema(description = "消息类型（100审批 200货主 300司机 400挂车 500车辆 600订单 700合同 800应收账款）", example = "100")
    private Integer msgType;

    @Schema(description = "消息子类型（主类型x10之后顺延，如审批开始1000）", example = "1000")
    private Integer msgSubType;

    @Schema(description = "接收者类型（1后管 2货主 3司机）", example = "1")
    private Integer receiverType;

    @Schema(description = "接收者id", example = "1001")
    private Long receiverId;

    @Schema(description = "企业id", example = "1")
    private Long enterpriseId;

    @Schema(description = "是否已读（true已读 false未读，不传查全部）", example = "false")
    private Boolean readFlag;

    @Schema(description = "标题（模糊匹配）", example = "运单审批")
    private String title;

    @Schema(description = "创建时间起", example = "2026-11-01 00:00:00")
    private LocalDateTime createTimeStart;

    @Schema(description = "创建时间止", example = "2026-11-30 23:59:59")
    private LocalDateTime createTimeEnd;
}
