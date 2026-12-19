package com.zeroone.star.project.j9.waybill;

import com.zeroone.star.project.dto.j9.waybill.voucher.VoucherDTO;
import com.zeroone.star.project.dto.j9.waybill.voucher.VoucherModifyDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillVoucherVO;

import java.util.List;

/**
 * 运单凭证接口
 */
public interface WaybillVoucherApis {

    /**
     * 添加凭证
     * @param voucherDTO 凭证信息
     * @return 新增凭证ID
     */
    JsonVO<Long> addVoucher(VoucherDTO voucherDTO);

    /**
     * 修改凭证
     * @param voucherModifyDTO 待修改的凭证信息
     * @return 是否修改成功
     */
    JsonVO<Boolean> modifyVoucher(VoucherModifyDTO voucherModifyDTO);

    /**
     * 删除凭证
     * @param id 凭证ID
     * @return 是否删除成功
     */
    JsonVO<Boolean> removeVoucher(Long id);

    /**
     * 根据运单ID获取凭证列表。
     * @param waybillId 运单ID
     * @return 凭证列表
     */
    JsonVO<List<WaybillVoucherVO>> getVoucherListByWaybillId(Long waybillId);

    /**
     * 根据凭证ID获取凭证详情。
     * @param waybillVoucherId 凭证ID
     * @return 凭证详情
     */
    JsonVO<WaybillVoucherVO> getVoucherDetail(Long waybillVoucherId);

}