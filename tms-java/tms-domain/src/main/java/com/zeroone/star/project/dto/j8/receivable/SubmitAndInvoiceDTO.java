package com.zeroone.star.project.dto.j8.receivable;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 描述：提交核算并开票入参
 * </p>
 * <p>对应表 t_receive_order（收款单）、t_receive_order_invoice（受票方信息）、
 * t_receive_order_mail_address（邮寄信息）</p>
 * <p>运单与收款单的处理同提交核算，多出来的是两处：收款单 make_invoice_flag 置 1，
 * 以及额外登记受票方与邮寄信息（开票状态只写到「待开票」，不写「已开票」）</p>
 * <p>字段命名与表字段驼峰一致：receive_person → receivePerson、receive_address → receiveAddress，
 * 便于反射 / MapStruct 做 DTO → 实体转换</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author wumeng
 * @version 1.0.0
 */
@Data
@Schema(description = "提交核算并开票入参")
public class SubmitAndInvoiceDTO {

    @Schema(description = "运单ID列表，必须传数组；只提交一张也要写成 [1]", example = "[1,2]")
    @NotEmpty(message = "运单ID不能为空")
    @JsonFormat(with = JsonFormat.Feature.ACCEPT_SINGLE_VALUE_AS_ARRAY)
    private List<Long> waybillIds;

    @Schema(description = "业务日期，提交后回写运单 business_date，并以此归集账期",
            type = "string", format = "date-time", example = "2026-11-18 09:30:00")
    @NotNull(message = "业务日期不能为空")
    private LocalDateTime businessDate;

    @Schema(description = "税点，写入收款单 tax_point", example = "0.06")
    @NotNull(message = "税点不能为空")
    private BigDecimal taxPoint;

    @Schema(description = "开票金额，可不传；不传时按本批运单应收合计回填，传入时不得大于本批应收合计",
            example = "1000.00")
    @Positive(message = "开票金额必须大于 0")
    private BigDecimal invoiceAmount;

    @Schema(description = "发票抬头", defaultValue = "深圳某某物流有限公司")
    @NotBlank(message = "发票名称不能为空")
    private String invoiceName;

    @Schema(description = "纳税人识别号", defaultValue = "91440300MA5FXXXX1X")
    @NotBlank(message = "纳税人识别号不能为空")
    private String invoiceNo;

    @Schema(description = "发票种类", defaultValue = "1")
    @NotNull(message = "发票种类不能为空")
    private Integer invoiceKindType;

    @Schema(description = "发票类型", defaultValue = "1")
    @NotNull(message = "发票类型不能为空")
    private Integer invoiceType;

    @Schema(description = "发票备注")
    private String invoiceRemark;

    @Schema(description = "开票电话，增值税专用发票必填")
    private String invoicePhone;

    @Schema(description = "开票银行，增值税专用发票必填")
    private String invoiceBankName;

    @Schema(description = "开户行号，增值税专用发票必填")
    private String invoiceBankNo;

    @Schema(description = "开票地址，增值税专用发票必填")
    private String invoiceAddress;

    @Schema(description = "开票附件")
    private String invoiceAttachment;

    @Schema(description = "收件人", defaultValue = "张三")
    @NotBlank(message = "收件人不能为空")
    private String receivePerson;

    @Schema(description = "收件人电话", defaultValue = "13800000000")
    @NotBlank(message = "收件人电话不能为空")
    private String receivePersonPhone;

    @Schema(description = "省份编码", defaultValue = "440000")
    private Integer receiveProvinceCode;

    @Schema(description = "省份名称", defaultValue = "广东省")
    private String receiveProvinceName;

    @Schema(description = "市编码", defaultValue = "440300")
    private Integer receiveCityCode;

    @Schema(description = "市名称", defaultValue = "深圳市")
    private String receiveCityName;

    @Schema(description = "区县编码", defaultValue = "440305")
    private Integer receiveDistrictCode;

    @Schema(description = "区县名称", defaultValue = "南山区")
    private String receiveDistrictName;

    @Schema(description = "详细地址", defaultValue = "科技园XX大厦18楼")
    @NotBlank(message = "详细地址不能为空")
    private String receiveAddress;

    @Schema(description = "收件人邮箱，电子发票推送用", defaultValue = "finance@example.com")
    private String email;
}
