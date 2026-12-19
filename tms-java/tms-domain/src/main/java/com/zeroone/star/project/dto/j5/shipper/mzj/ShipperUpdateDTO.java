package com.zeroone.star.project.dto.j5.shipper.mzj;

import com.zeroone.star.project.dto.j5.shipper.ShipperContactDTO;
import com.zeroone.star.project.dto.j5.shipper.ShipperInvoiceDTO;
import com.zeroone.star.project.dto.j5.shipper.ShipperMailAddressDTO;
import com.zeroone.star.project.dto.j5.shipper.ShipperPaymentWayDTO;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.Valid;
import jakarta.validation.constraints.*;
import lombok.Data;

import java.math.BigDecimal;
import java.util.List;

/**
 * <p>
 * 描述：修改货主信息, 主表: t_shipper; 子表: t_shipper_type,t_shipper_contact,t_shipper_invoice,t_shipper_payment_way,t_shipper_mail_address
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */
@Data
@Schema(description = "修改货主信息入参")
public class ShipperUpdateDTO {

    /* ================= 主表 ================= */

    @Schema(description = "货主名称; t_shipper.consignor", example = "星辰物流有限公司", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "货主名称不能为空")
    @Size(max = 50, message = "货主名称不能超过50个字符")
    private String consignor;

    @Schema(description = "货主简称; t_shipper.short_name", example = "星辰物流", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotBlank(message = "货主简称不能为空")
    @Size(max = 50)
    private String shortName;

    @Schema(description = "货主类型, 0企业 1个人; t_shipper.shipper_nature", requiredMode = Schema.RequiredMode.REQUIRED)
    @NotNull(message = "货主类型不能为空")
    private Integer shipperNature;

    @Schema(description = "业务负责人id; t_shipper.manager_id")
    private Long managerId;

    @Schema(description = "客服负责人id; t_shipper.customer_service_id")
    private Long customerServiceId;

    @Schema(description = "营业执照编号; t_shipper.consignor_id")
    @Size(max = 50)
    private String consignorId;

    @Schema(description = "营业执照图片; t_shipper.consignor_image")
    @Size(max = 500)
    private String consignorImage;

    @Schema(description = "是否开票 0否 1是; t_shipper.make_invoice_flag", example = "1")
    private Integer makeInvoiceFlag;

    @Schema(description = "税点; t_shipper.tax_point", example = "9.000")
    @Digits(integer = 3, fraction = 3, message = "税点最多3位整数3位小数")
    private BigDecimal taxPoint;

    @Schema(description = "所在地区; t_shipper.area", example = "zhengzhou")
    private String area;

    @Schema(description = "标签; t_shipper.tag_type")
    private Integer tagType;

    @Schema(description = "等级; t_shipper.grade")
    private Integer grade;

    @Schema(description = "账期(天); t_shipper.account_period")
    @Min(value = 0, message = "账期不能为负数")
    private Integer accountPeriod;

    @Schema(description = "备注; t_shipper.remark")
    @Size(max = 5000)
    private String remark;

    @Schema(description = "附件; t_shipper.attachment")
    @Size(max = 5000)
    private String attachment;


    /* ================= 关联子表 ================= */

    @Schema(description = "业务关系(可多选), 0客户 1工厂 table:t_shipper_type", example = "[0,1]")
    private List<Integer> shipperTypeList;

    @Valid
    @Schema(description = "联系人信息 dto:ShipperContactDTO; table:t_shipper_contact")
    private List<ShipperContactDTO> contactList;

    @Valid
    @Schema(description = "开票信息 dto:ShipperInvoiceDTO; table:t_shipper_invoice")
    private List<ShipperInvoiceDTO> invoiceList;

    @Valid
    @Schema(description = "银行账户信息 dto:ShipperPaymentWayDTO; table:t_shipper_payment_way")
    private List<ShipperPaymentWayDTO> paymentWayList;

    @Valid
    @Schema(description = "邮寄信息 dto:ShipperMailAddressDTO; table:t_shipper_mail_address")
    private List<ShipperMailAddressDTO> mailAddressList;
}