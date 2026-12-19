package com.zeroone.star.project.dto.j5.shipper.zzh;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotEmpty;
import lombok.Data;

/**
 * @author j5-zzh
 * @version 1.0.0
 */
@Data
@Schema(description = "新增联系人板块")
public class ContactAddDTO {
    //附件信息：营业执照，
    @Schema(description = "附件")
    private String attachment;
    @NotEmpty(message = "联系人信息至少一条")
    @Schema(description = "联系人姓名")
    private String contactName;
    @Schema(description = "联系人电话")
    private String contactPhone;
    @Schema(description = "联系人职位")
    private String position;
    @Schema(description = "备注")
    private String remark;


}
