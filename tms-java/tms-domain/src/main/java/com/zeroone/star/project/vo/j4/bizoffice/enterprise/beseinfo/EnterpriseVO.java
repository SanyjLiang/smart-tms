package com.zeroone.star.project.vo.j4.bizoffice.enterprise.beseinfo;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：企业信息显示数据对象（基础信息）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 读者
 * @version 1.0.0
 */
@Data
@Schema(description = "企业信息显示数据对象")
public class EnterpriseVO {

    @Schema(description = "企业Id", example = "2")
    private Long enterpriseId;

    @Schema(description = "企业名称", example = "智运物流")
    private String enterpriseName;

    @Schema(description = "企业简称", example = "智运")
    private String enterpriseShortName;

    @Schema(description = "企业Logo")
    private String enterpriseLogo;

    @Schema(description = "域名列表，逗号分割（多个以英文逗号分隔）", example = "lab.tms.1024lab.net,localhost:60001")
    private String domainName;

    @Schema(description = "统一社会信用代码", example = "4029222124324")
    private String unifiedSocialCreditCode;

    @Schema(description = "道路运输经营许可证")
    private String networkFreightTransportCode;

    @Schema(description = "联系人", example = "1024lab")
    private String contact;

    @Schema(description = "联系人电话", example = "13700000001")
    private String contactPhone;

    @Schema(description = "邮箱")
    private String email;

    @Schema(description = "省份", example = "440000")
    private Integer province;

    @Schema(description = "省份名称")
    private String provinceName;

    @Schema(description = "市")
    private Integer city;

    @Schema(description = "城市名称")
    private String cityName;

    @Schema(description = "区县")
    private Integer district;

    @Schema(description = "区县名称")
    private String districtName;

    @Schema(description = "详细地址")
    private String address;

    @Schema(description = "营业执照")
    private String businessLicense;

    @Schema(description = "站点名称", example = "智运TMS")
    private String websiteName;

    @Schema(description = "站点备案号")
    private String beiAnNo;

    @Schema(description = "站点描述（富文本HTML）")
    private String websiteDesc;

    @Schema(description = "类型", example = "1")
    private Integer type;

    @Schema(description = "是否平台端账号", example = "false")
    private Boolean platformFlag;

    @Schema(description = "禁用状态（false 启用，true 禁用）", example = "false")
    private Boolean disabledFlag;

    @Schema(description = "创建人名称", example = "管理员")
    private String createUserName;

    @Schema(description = "创建时间", example = "2026-11-20 10:00:00")
    private LocalDateTime createTime;
}
