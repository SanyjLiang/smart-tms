package com.zeroone.star.project.vo.j7.maintain;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：保险信息列表与编辑回显数据
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author yuji
 * @version 1.0.0
 */
@Data
@Schema(description = "保险信息")
public class InsuranceVO {

    @Schema(description = "保险ID", example = "1001")
    private Long insuranceId;

    @Schema(description = "保单号", example = "76124s2215691")
    private String policyNumber;

    @Schema(description = "保险公司代码", example = "PICC")
    private String insuranceCompanyCode;

    @Schema(description = "保险公司名称", example = "中国人民财产保险股份有限公司")
    private String insuranceCompanyName;

    @Schema(description = "保险类型：1商业险，2交强险，3超赔险，4雇主责任险，5车船税，6驾乘险",
            example = "1")
    private Integer insuranceType;

    @Schema(description = "保险类型名称", example = "商业险")
    private String insuranceTypeName;

    @Schema(description = "保险对象类型：1车辆，2挂车", example = "1")
    private Integer moduleType;

    @Schema(description = "保险对象类型名称", example = "车辆")
    private String moduleTypeName;

    @Schema(description = "保险对象ID", example = "1001")
    private Long moduleId;

    @Schema(description = "保险对象名称（车牌号或托架号）", example = "豫C8763S")
    private String moduleName;

    @Schema(description = "保险金额", example = "1000.00")
    private BigDecimal insuranceAmount;

    @Schema(description = "保险单费用", example = "500.00")
    private BigDecimal policyInsuranceAmount;

    @Schema(description = "投保时间", example = "2026-01-01")
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDate effectDate;

    @Schema(description = "有效期至", example = "2026-12-31")
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDate expireDate;

    @Schema(description = "登记日期", example = "2026-01-01")
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDate enrollDate;

    @Schema(description = "附件地址", example = "group1/M00/00/00/insurance.pdf")
    private String attachment;

    @Schema(description = "备注", example = "年度商业险")
    private String remark;

    @Schema(description = "创建人ID", example = "1")
    private Long createUserId;

    @Schema(description = "创建人姓名", example = "管理员")
    private String createUserName;

    @Schema(description = "更新人ID", example = "1")
    private Long updateUserId;

    @Schema(description = "更新人姓名", example = "管理员")
    private String updateUserName;

    @Schema(description = "更新时间", example = "2026-01-01 10:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime updateTime;

    @Schema(description = "创建时间", example = "2026-01-01 10:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;
}
