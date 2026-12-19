package com.zeroone.star.project.dto.j5.shipper.zzh;

import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Size;
import lombok.Data;

import java.math.BigDecimal;
import java.util.List;

/**
 * 描述：新增货主入参
 * @author j5-zzh
 * @version 1.0.0
 */
@Data
@Schema(description = "新增货主入参")
public class ShipperAddDTO {
    @NotBlank(message = "货主名称不能为空")
    @Size(max = 50, message = "货主名称不能超过50个字符")
    @Schema(description = "货主名称", example = "才寻鲲", requiredMode = Schema.RequiredMode.REQUIRED)
    private String consignor;

    @NotBlank(message = "货主简称不能为空")
    @Size(max = 50, message = "货主简称不能超过50个字符")
    @Schema(description = "货主简称", example = "才寻")
    private String shortName;

    @Schema(description = "货主类型，0企业 1个人", example = "0")
    private int shipperNature;

    @NotNull(message = "业务负责人不能为空")
    @Schema(description = "业务负责人id", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long managerId;

    @Schema(description = "是否开发票", example = "0")
    private int make_invoice_flag;

    @Schema(description = "税点", example = "9.00")
    private BigDecimal taxPoint;

    @Schema(description = "所在地区")
    private String area;

    @Schema(description = "等级")
    private int grade;

    @Schema(description = "客服负责人id")
    private long customerServiceId;

    @Schema(description = "账期", example = "30")
    private int accountPeriod;

    @Schema(description = "备注")
    private String remark;

    @Schema(description = "标签")
    private int tagType;

    @Schema(description = "营业执照编号（社会信用统一代码）")
    private String consignorId;

    @Schema(description = "业务关系")
    private Integer shipperType;

    @Schema(description = "营业执照图片")
    private String consignorImage;

    @Schema(description = "附件")
    private String attachment;

    @Valid
    @NotEmpty(message = "联系人信息至少一条")
    @Schema(description = "联系人信息")
    private List<ContactAddDTO> contacts;

    @Valid
    @Schema(description = "开票信息")
    private List<NewInvoiceAddDTO> invoices;

    @Valid
    @Schema(description = "银行账户信息")
    private List<BankNewsAddDTO> bankAccounts;

    @Valid
    @Schema(description = "邮寄信息")
    private List<NewAddressAddDTO> addresses;
}
