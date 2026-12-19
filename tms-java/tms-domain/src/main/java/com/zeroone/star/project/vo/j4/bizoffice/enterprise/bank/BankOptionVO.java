package com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank;

import com.fasterxml.jackson.databind.annotation.JsonSerialize;
import com.fasterxml.jackson.databind.ser.std.ToStringSerializer;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：银行选择项（付款时选择银行的下拉数据）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
@Data
@Schema(description = "银行选择项（付款选银行下拉）")
public class BankOptionVO {

    @Schema(description = "银行信息ID：雪花ID，按字符串返回，作为下拉框的 value（与编辑、删除入参格式一致，不要转 Number）",
            type = "string", example = "2124132801920163841")
    @JsonSerialize(using = ToStringSerializer.class)
    private Long bankId;

    @Schema(description = "开户银行，下拉框 label 的主体", example = "中国工商银行")
    private String bankName;

    @Schema(description = "账户名称，选中后回填付款单 pay_account_name", example = "上海某某物流有限公司")
    private String accountName;

    @Schema(description = "账号，下拉框 label 的后缀，选中后回填付款单 pay_bank_account", example = "6222020202020202020")
    private String accountNumber;


}
