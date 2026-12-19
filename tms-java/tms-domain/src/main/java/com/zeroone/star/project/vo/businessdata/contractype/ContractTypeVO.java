package com.zeroone.star.project.vo.businessdata.contractype;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;

/**
 * <p>
 * 描述：合同类型VO
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j6
 * @since 2026-11-17
 */
@Schema(description = "合同类型VO")
public class ContractTypeVO {
    @Schema(description = "合同类型ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long contractTypeId;
    @Schema(description = "合同类型名称", example = "普通货物运输合同", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contractTypeName;
    @Schema(description = "合同类型排序", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer contractSort;
    @Schema(description = "合同类型备注", example = "这是普通货物运输合同", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contractTypeRemark;
    @Schema(description = "合同模板ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long contractTemplateId;
    @Schema(description = "合同模板类型 1、委托运输协议 5、公路运输合同 10、集装箱运输合同", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer contractTemplateType;
    @Schema(description = "创建人", example = "张三", requiredMode = Schema.RequiredMode.REQUIRED)
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private String createUserName;
    @Schema(description = "创建时间", example = "2026-11-17 12:00:00", requiredMode = Schema.RequiredMode.REQUIRED)
    private String createTime;
}
