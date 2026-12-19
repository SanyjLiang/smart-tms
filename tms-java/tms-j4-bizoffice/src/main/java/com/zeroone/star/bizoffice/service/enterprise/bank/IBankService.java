package com.zeroone.star.bizoffice.service.enterprise.bank;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.bizoffice.entity.enterprise.bank.OaBankDO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.bank.BankAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.bank.BankUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.bank.BankQuery;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank.BankOptionVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank.BankVO;

import java.util.List;

/**
 * <p>
 * 描述：OA银行信息 服务类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
public interface IBankService extends IService<OaBankDO> {

    /**
     * 分页查询银行账户列表（账户完整字段）
     *
     * @param query 查询条件（关键字、创建时间区间、分页参数）
     * @return 银行账户分页数据
     */
    PageDTO<BankVO> listBank(BankQuery query);

    /**
     * 查询未删除、未禁用的银行账户选项（付款选银行用）
     *
     * @param enterpriseId 企业ID，可为空
     * @return 银行选择项列表
     */
    List<BankOptionVO> listBankOption(Long enterpriseId);

    /**
     * 新建银行信息
     *
     * @param bankAddDTO 新建银行信息数据
     * @return 是否新建成功
     */
    boolean addBank(BankAddDTO bankAddDTO);

    /**
     * 编辑银行信息
     *
     * @param bankUpdateDTO 编辑银行信息数据
     * @return 是否编辑成功
     */
    boolean updateBank(BankUpdateDTO bankUpdateDTO);

    /**
     * 删除当前企业的银行信息
     *
     * @param bankId 银行信息ID
     * @return 是否删除成功
     */
    boolean removeBank(Long bankId);
}
