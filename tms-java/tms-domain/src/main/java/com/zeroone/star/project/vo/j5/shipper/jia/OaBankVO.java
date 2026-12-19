package com.zeroone.star.project.vo.j5.shipper.jia;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;

@Data
@Schema(description = "开户行信息")
public class OaBankVO {
    @Schema(description = "开户行ID")
    private Long bankId;
    @Schema(description = "开户行名称")
    private String bankName;
    @Schema(description = "账户名称")
    private String accountName;
    @Schema(description = "银行账号")
    private String accountNumber;
    @Schema(description = "备注")
    private String remark;
    @Schema(description = "业务标志")
    private Integer businessFlag;
    @Schema(description = "禁用状态,0表示未禁用，1表示禁用", example = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer disabledFlag;
    @Schema(description = "创建人姓名")
    private String createUserName;
    @Schema(description = "创建时间")
    private LocalDateTime createTime;
}
