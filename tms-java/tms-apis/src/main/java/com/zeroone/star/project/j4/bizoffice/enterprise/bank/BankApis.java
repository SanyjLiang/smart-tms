package com.zeroone.star.project.j4.bizoffice.enterprise.bank;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.bank.BankAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.bank.BankUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.bank.BankQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank.BankOptionVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank.BankVO;

import java.util.List;

/**
 * <p>
 * 描述：OA银行信息接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
public interface BankApis {

    /**
     * 获取银行账户列表（条件+分页）
     * <p>按关键字（开户银行 / 账户名称 / 账号 / 创建人）与创建时间区间分页查询，
     * 固定过滤已逻辑删除的记录</p>
     *
     * @param query 查询条件（含分页参数）
     * @return 银行账户分页数据
     */
    JsonVO<PageDTO<BankVO>> queryBankList(BankQuery query);

    /**
     * 获取银行名称列表
     * <p>付款时选择银行用：返回未删除、未禁用的银行账户选项（含开户银行、账户名称、账号），
     * 下拉框以「开户银行 + 账号」作为显示文本，以 {@code bankId} 作为取值，
     * 选中后回填付款单的付款银行 / 付款账户名 / 付款银行账号</p>
     *
     * @param enterpriseId 企业ID；不传默认按当前登录企业（当前用户授权企业范围内）
     * @return 银行选择项列表
     */
    JsonVO<List<BankOptionVO>> queryBankNameList(Long enterpriseId);

    /**
     * 新建银行信息
     *
     * @param bankAddDTO 新建银行信息数据
     * @return 新建结果
     */
    JsonVO<String> addBank(BankAddDTO bankAddDTO);

    /**
     * 编辑银行信息
     *
     * @param bankUpdateDTO 编辑银行信息数据
     * @return 编辑结果
     */
    JsonVO<String> updateBank(BankUpdateDTO bankUpdateDTO);

    /**
     * 删除银行信息
     *
     * @param bankId 银行信息ID
     * @return 删除结果
     */
    JsonVO<String> removeBank(Long bankId);
}
