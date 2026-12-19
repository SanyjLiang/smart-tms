package com.zeroone.star.tmsShipper.entity;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;
import java.io.Serializable;
@Data
@TableName("t_shipper")
public class tShipper implements Serializable {
    @TableId(value = "shipper_id",type = IdType.ASSIGN_ID)
    private Long shipperId;
    private int verifyFlag;
}
