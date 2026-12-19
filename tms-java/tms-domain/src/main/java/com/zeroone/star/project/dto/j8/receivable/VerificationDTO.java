package com.zeroone.star.project.dto.j8.receivable;

import com.zeroone.star.project.dto.FileDTO;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import lombok.Data;
import java.math.BigDecimal;
import java.util.List;

/**
 * <p>
 * 描述：确认核销入参
 * </p>
 * <p>对应表 t_receive_order_verification（收款单-核销记录）</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Data
@Schema(description = "确认核销入参")
@NotNull(message = "核销入参不能为空")
public class VerificationDTO {

    @Schema(description = "收款单ID", defaultValue = "1")
    @NotNull(message = "请选择收款单")
    private Long receiveOrderId;

    @Schema(description = "核销金额", defaultValue = "1000.0000")
    @NotNull(message = "核销金额不能为空")
    private BigDecimal verificationAmount;

    @Schema(description = "核销日期", type = "string", format = "date-time", defaultValue = "2026-11-18 10:00:00")
    @NotBlank(message = "核销日期不能为空")
    private String verificationTime;

    @Schema(description = "账户Id", defaultValue = "1")
    @NotNull(message = "账户Id为空")
    private Long bankId;

    @Schema(description = "收款公司Id；不传时服务端取当前登录企业（前端可不传）", defaultValue = "1")
    private Long enterpriseId;

    @Schema(description = "流水单号", defaultValue = "2026111800001")
    @NotBlank(message = "流水单号不能为空")
    private String sequenceCode;

    @Schema(description = "凭证文件数组（先调 /support/file/upload 上传；落库取第一个文件的 url）",
            example = "[{\"url\":\"group1/M00/00/00/demo.jpg\",\"name\":\"凭证.jpg\",\"size\":102400}]")
    @NotEmpty(message = "核销凭证不能为空")
    private List<FileDTO> attachment;

    @Schema(description = "备注", defaultValue = "")
    private String remark;
}
