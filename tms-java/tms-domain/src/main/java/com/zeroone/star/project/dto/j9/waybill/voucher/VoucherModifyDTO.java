package com.zeroone.star.project.dto.j9.waybill.voucher;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.fasterxml.jackson.annotation.JsonIgnore;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.AssertTrue;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;

@Data
@Schema(description = "修改运单凭证参数")
public class VoucherModifyDTO {

    @Schema(description = "凭证ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "凭证ID不能为空")
    @Positive(message = "凭证ID必须大于0")
    private Long waybillVoucherId;

    @Schema(description = "凭证附件", example = "pr/waybill-voucher/xxx.png")
    @Size(max = 2000, message = "凭证附件长度不能超过2000")
    private String attachment;

    @Schema(description = "人车合影", example = "pr/waybill-voucher/xxx.png")
    @Size(max = 2000, message = "人车合影长度不能超过2000")
    private String sceneAttachment;

    @Schema(description = "磅单", example = "pr/waybill-voucher/xxx.png")
    @Size(max = 2000, message = "磅单长度不能超过2000")
    private String poundListAttachment;

    @Schema(description = "磅单重量", example = "12.500")
    private BigDecimal poundListQuantity;

    @Schema(description = "上传时间", example = "2026-11-21 20:48:07")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;

    @Schema(description = "位置", example = "河南省洛阳市")
    @Size(max = 100, message = "位置长度不能超过100")
    private String location;

    @Schema(description = "经度", example = "112.454308")
    private BigDecimal longitude;

    @Schema(description = "纬度", example = "34.619247")
    private BigDecimal latitude;

    @Schema(description = "地区code（定位自动带出，无需手动输入）")
    @Size(max = 100, message = "地区code长度不能超过100")
    private String adcode;

    @JsonIgnore
    @AssertTrue(message = "经度整数位不能超过14位，小数位不能超过6位")
    public boolean isLongitudeValid() {
        return fitsDigits(longitude);
    }

    @JsonIgnore
    @AssertTrue(message = "纬度整数位不能超过14位，小数位不能超过6位")
    public boolean isLatitudeValid() {
        return fitsDigits(latitude);
    }

    private static boolean fitsDigits(BigDecimal value) {
        if (value == null) {
            return true;
        }
        int scale = Math.max(value.scale(), 0);
        int integerDigits = value.precision() - value.scale();
        return scale <= 6 && integerDigits <= 14;
    }
}
