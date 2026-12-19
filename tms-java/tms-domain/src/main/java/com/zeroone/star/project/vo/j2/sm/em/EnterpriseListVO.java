package com.zeroone.star.project.vo.j2.sm.em;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * 企业列表显示对象
 */
@Schema(description = "企业列表显示对象")
@Data
public class EnterpriseListVO {
    /**
     * 企业ID，行的唯一标识，详情/编辑/删除/启禁用都依赖它
     */
    @Schema(description = "企业ID", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long enterpriseId;

    /**
     * 企业Logo，存储 t_file.file_key，前端按前缀拼可访问地址
     */
    @Schema(description = "企业Logo，存储 t_file.file_key", example = "pu/common/logo_zy.png")
    private String enterpriseLogo;

    /**
     * 企业名称
     */
    @Schema(description = "企业名称", example = "零壹科技有限公司", requiredMode = Schema.RequiredMode.REQUIRED)
    private String enterpriseName;

    /**
     * 企业简称，展示在企业名称下方
     */
    @Schema(description = "企业简称", example = "零壹科技")
    private String enterpriseShortName;

    /**
     * 是否平台端账号 0否 1是，为1时展示「平台端」徽标
     */
    @Schema(description = "是否平台端账号 0否 1是", example = "0")
    private Integer platformFlag;

    /**
     * 统一社会信用代码
     */
    @Schema(description = "统一社会信用代码", example = "91110108MA01ABCD2X", requiredMode = Schema.RequiredMode.REQUIRED)
    private String unifiedSocialCreditCode;

    /**
     * 联系人
     */
    @Schema(description = "联系人", example = "张明", requiredMode = Schema.RequiredMode.REQUIRED)
    private String contact;

    /**
     * 联系人电话，展示在联系人下方
     */
    @Schema(description = "联系人电话", example = "13800138001")
    private String contactPhone;

    /**
     * 省份名称
     */
    @Schema(description = "省份名称", example = "北京市")
    private String provinceName;

    /**
     * 城市名称
     */
    @Schema(description = "城市名称", example = "北京市")
    private String cityName;

    /**
     * 区县名称
     */
    @Schema(description = "区县名称", example = "海淀区")
    private String districtName;

    /**
     * 企业类型 1非网络货运平台企业 2网络货运平台企业
     */
    @Schema(description = "企业类型 1非网络货运平台企业 2网络货运平台企业", example = "1")
    private Integer type;

    /**
     * 禁用状态 0启用 1禁用
     */
    @Schema(description = "禁用状态 0启用 1禁用", example = "0")
    private Integer disabledFlag;
}
