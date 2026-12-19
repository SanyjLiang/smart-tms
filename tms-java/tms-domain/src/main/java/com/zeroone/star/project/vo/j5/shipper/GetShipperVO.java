package com.zeroone.star.project.vo.j5.shipper;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.math.BigDecimal;
import java.util.Date;

/**
 * <p>
 * 描述：货主详情VO，基础字段对齐 zo_tms.t_shipper（36列），
 * 另含由联表查询得到的企业名称、负责人姓名、业务关系、最近跟进等派生字段。
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
@Data
@Schema(description = "货主相关信息VO")
public class GetShipperVO {

    @Schema(description = "货主ID，t_shipper.shipper_id", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long shipperId;

    // ==================== 基础信息 ====================

    @Schema(description = "所属公司ID，t_shipper.enterprise_id")
    private Long enterpriseId;

    @Schema(description = "所属公司名称，来自 t_oa_enterprise.enterprise_name")
    private String enterpriseName;

    @Schema(description = "货主名称，t_shipper.consignor", requiredMode = Schema.RequiredMode.REQUIRED)
    private String consignor;

    @Schema(description = "货主简称，t_shipper.short_name")
    private String shortName;

    @Schema(description = "往来单位性质：0企业 1个人", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer shipperNature;

    @Schema(description = "业务关系：0客户 1工厂，来自 t_shipper_type.shipper_type")
    private Integer shipperType;

    @Schema(description = "社会信用统一代码（营业执照号），t_shipper.consignor_id")
    private String consignorId;

    @Schema(description = "社会信用统一代码图片（营业执照），t_shipper.consignor_image")
    private String consignorImage;

    @Schema(description = "往来机构电话，t_shipper.shipper_phone")
    private String shipperPhone;

    @Schema(description = "传真，t_shipper.fax")
    private String fax;

    @Schema(description = "标签，t_shipper.tag_type")
    private Integer tagType;

    @Schema(description = "等级，t_shipper.grade")
    private Integer grade;

    @Schema(description = "所在地区，t_shipper.area")
    private String area;

    @Schema(description = "详细地址，t_shipper.address")
    private String address;

    @Schema(description = "备注，t_shipper.remark")
    private String remark;

    @Schema(description = "附件，t_shipper.attachment")
    private String attachment;

    @Schema(description = "助记码，t_shipper.mnemonic_code")
    private String mnemonicCode;

    // ==================== 法人信息 ====================

    @Schema(description = "法人姓名")
    private String legalPersonName;

    @Schema(description = "法人身份证号")
    private String legalPersonIdNumber;

    @Schema(description = "法人电话")
    private String legalPersonPhone;

    // ==================== 负责人 ====================

    @Schema(description = "业务负责人ID，t_shipper.manager_id")
    private Long managerId;

    @Schema(description = "业务负责人姓名，来自 t_employee.actual_name")
    private String managerName;

    @Schema(description = "客服负责人ID，t_shipper.customer_service_id")
    private Long customerServiceId;

    @Schema(description = "客服负责人姓名，来自 t_employee.actual_name")
    private String customerServiceName;

    // ==================== 开票与账期 ====================

    @Schema(description = "是否需要开票：0否 1是")
    private Integer makeInvoiceFlag;

    @Schema(description = "税点，decimal(6,3)")
    private BigDecimal taxPoint;

    @Schema(description = "是否扣税：0否 1是")
    private Integer deductTaxFlag;

    @Schema(description = "扣税比例，decimal(5,2)")
    private BigDecimal deductTaxRatio;

    @Schema(description = "账期")
    private Integer accountPeriod;

    // ==================== 状态 ====================

    @Schema(description = "校验状态：0待校验 1已校验")
    private Integer verifyFlag;

    @Schema(description = "审核状态：1待审核 2审核通过 3审核驳回")
    private Integer auditStatus;

    @Schema(description = "审核备注，t_shipper.audit_remark")
    private String auditRemark;

    @Schema(description = "禁用状态：0正常 1禁用")
    private Integer disableFlag;

    // ==================== 最近跟进（t_shipper_track 最新一条） ====================

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "最近跟进时间，取 t_shipper_track 最新一条的 track_time", example = "2026-11-21 10:00:00")
    private Date trackTime;

    @Schema(description = "最近跟进记录，取 t_shipper_track 最新一条的 track_content")
    private String trackContent;

    // ==================== 审计字段 ====================

    @Schema(description = "创建人ID，t_shipper.create_user_id")
    private Long createUserId;

    @Schema(description = "创建人姓名，t_shipper.create_user_name")
    private String createUserName;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "创建时间", example = "2026-11-21 10:00:00")
    private Date createTime;

    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    @Schema(description = "更新时间", example = "2026-11-21 10:00:00")
    private Date updateTime;
}
