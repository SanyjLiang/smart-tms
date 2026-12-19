package com.zeroone.star.j9.transport.waybill.service;

import com.zeroone.star.project.dto.j9.waybill.voucher.VoucherDTO;
import com.zeroone.star.project.dto.j9.waybill.voucher.VoucherModifyDTO;
import com.zeroone.star.project.vo.j9.waybill.WaybillVoucherVO;

import java.util.List;

/**
 * 运单凭证业务接口。
 */
public interface WaybillVoucherService {

    /**
     * 新增凭证。
     * @param voucherDTO 凭证信息
     * @return 新增凭证ID
     */
    Long addVoucher(VoucherDTO voucherDTO);

    /**
     * 修改凭证。
     * @param voucherModifyDTO 待修改的凭证信息
     * @return 是否修改成功
     */
    boolean modifyVoucher(VoucherModifyDTO voucherModifyDTO);

    /**
     * 删除凭证。
     * @param id 凭证ID
     * @return 是否删除成功
     */
    boolean removeVoucher(Long id);

    /**
     * 根据运单ID查询凭证列表。
     * @param waybillId 运单ID
     * @return 凭证列表
     */
    List<WaybillVoucherVO> listByWaybillId(Long waybillId);

    /**
     * 根据凭证ID查询凭证详情。
     * @param waybillVoucherId 凭证ID
     * @return 凭证详情
     */
    WaybillVoucherVO getVoucherDetail(Long waybillVoucherId);
}