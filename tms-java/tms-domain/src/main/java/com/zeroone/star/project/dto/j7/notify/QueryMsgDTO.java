package com.zeroone.star.project.dto.j7.notify;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * 消息列表查询对象（条件+分页）
 */
@Data
@EqualsAndHashCode(callSuper = true)
@Schema(description = "消息列表查询对象")
public class QueryMsgDTO extends PageQuery {

    @Schema(description = "查询关键词（标题/内容模糊匹配）", example = "审批")
    private String keyword;

    @Schema(description = "消息类型 100审批 200货主 300司机 400挂车 500车辆 600订单 700合同 800应收账款")
    private Integer msgType;

    @Schema(description = "消息子类型 消息主类型x10之后顺延，例如：审批1000 货主2000 司机3000")
    private Integer msgSubType;

    @Schema(description = "是否已读 0未读 1已读")
    private Integer readFlag;
}
