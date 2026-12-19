package com.zeroone.star.project.vo.j3.contracttype;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：ContractType列表显示对象
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-21
 */
@Data
@Schema(description = "ContractType列表显示对象")
public class ContractTypeVO implements Serializable {

    private static final long serialVersionUID = 1L;

    @Schema(description = "合同类型ID", example = "1")
    private Long contractTypeId;

    @Schema(description = "项目名称", example = "集装箱运输合同")
    private String name;

    @Schema(description = "排序", example = "1")
    private Integer seq;

    @Schema(description = "备注", example = "集装箱进出口运输")
    private String remark;

    @Schema(description = "合同模板id", example = "1")
    private Long templateId;

    @Schema(description = "合同模板类型 1、委托运输协议 5、公路运输合同 10、集装箱运输合同", example = "10")
    private Integer templateType;

    @Schema(description = "创建人名称", example = "张明")
    private String createUserName;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @Schema(description = "创建时间", example = "2026-11-20 10:00:00")
    private LocalDateTime createTime;
}
