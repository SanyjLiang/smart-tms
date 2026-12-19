package com.zeroone.star.bizoffice.mapper.enterprise.bank;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.zeroone.star.bizoffice.entity.enterprise.bank.OaBankDO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.bank.BankQuery;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank.BankOptionVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.bank.BankVO;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 描述：OA银行信息 Mapper 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
public interface BankMapper extends BaseMapper<OaBankDO> {

    /**
     * 分页查询银行账户列表（账户完整字段）
     *
     * @param page  分页参数
     * @param query 查询条件（关键字、创建时间区间）
     * @return 银行账户分页结果
     */
    IPage<BankVO> selectBankList(IPage<BankVO> page, @Param("query") BankQuery query);

    /**
     * 查询未删除、未禁用的银行账户选项（付款选银行用）
     *
     * @param enterpriseId 企业ID，可为空
     * @return 银行选择项列表
     */
    List<BankOptionVO> selectBankOptionList(@Param("enterpriseId") Long enterpriseId);
    /**
     * 根据银行信息ID执行逻辑删除
     *
     * @param bankId 银行信息ID
     * @return 受影响的行数
     */
    int logicDeleteBankById(@Param("bankId") Long bankId);
}
