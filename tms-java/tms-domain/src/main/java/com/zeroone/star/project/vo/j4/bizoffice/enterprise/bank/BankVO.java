package com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：银行信息显示
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
@Data
@Schema(description = "银行信息显示")
public class BankVO {

    @Schema(description = "银行信息ID：雪花ID，按字符串返回（与编辑、删除入参格式一致，不要转 Number）",
            type = "string", example = "2124132801920163841")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long bankId;

    @Schema(description = "开户银行", example = "中国工商银行")
    private String bankName;

    @Schema(description = "账户名称", example = "上海某某物流有限公司")
    private String accountName;

    @Schema(description = "账号", example = "6222020202020202020")
    private String accountNumber;

    @Schema(description = "备注", example = "备注信息")
    private String remark;

    @Schema(description = "是否对公", example = "true")
    private Boolean businessFlag;

    @Schema(description = "企业ID（可能超过 JS 安全整数，按字符串返回，不要转 Number）",
            type = "string", example = "1")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long enterpriseId;

    @Schema(description = "企业名称", example = "上海某某物流有限公司")
    private String enterpriseName;

    @Schema(description = "禁用状态", example = "false")
    private Boolean disabledFlag;

    @Schema(description = "创建人ID（可能超过 JS 安全整数，按字符串返回，不要转 Number）",
            type = "string", example = "1")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long createUserId;

    @Schema(description = "创建人名称", example = "admin")
    private String createUserName;

    @Schema(description = "创建时间", example = "2022-01-01 12:00:00")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;


}
