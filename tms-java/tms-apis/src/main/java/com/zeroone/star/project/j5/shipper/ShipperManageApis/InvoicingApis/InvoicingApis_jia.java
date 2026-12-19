package com.zeroone.star.project.j5.shipper.ShipperManageApis.InvoicingApis;

import com.zeroone.star.project.dto.j5.shipper.jia.ModifyInvoiceDTO;
import com.zeroone.star.project.vo.JsonVO;
import org.springframework.web.bind.annotation.RequestBody;
import java.util.List;

/**
 * <p>描述：开票管理接口</p>
 */
public interface InvoicingApis_jia {

    /**
     * 修改开票
     *
     * @param modifyInvoiceDTO 修改开票参数
     * @return 影响行数
     */
    JsonVO<Integer> modifyInvoice(@RequestBody ModifyInvoiceDTO modifyInvoiceDTO);

    /**
     * 删除开票
     *
     * @param invoiceIdList 开票记录ID列表
     * @return 影响行数
     */
    JsonVO<Integer> deleteInvoices(@RequestBody List<Long> invoiceIdList);
}
