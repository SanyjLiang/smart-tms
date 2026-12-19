package com.zeroone.star.project.vo.j3.costitem;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：CostItem列表显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "CostItem列表显示对象")
public class CostItemVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "费用项目ID", example = "1")
    private Long costItemId;

    @Schema(description = "项目名称", example = "基础运费")
    private String name;

    @Schema(description = "排序", example = "1")
    private Integer seq;

    @Schema(description = "类型 1、应付 50、应收", example = "1")
    private Integer type;

    @Schema(description = "分类 1、运费 10、异常费用 15、油卡 100、其他", example = "1")
    private Integer category;

    @Schema(description = "备注", example = "正常运输的基础运费")
    private String remark;

    @Schema(description = "创建人名称", example = "张明")
    private String createUserName;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @Schema(description = "创建时间", example = "2026-11-20 10:00:00")
    private LocalDateTime createTime;
}
