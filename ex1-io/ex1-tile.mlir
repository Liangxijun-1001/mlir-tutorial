#map = affine_map<(d0, d1) -> (d0, d1)>

func.func @test_group_pass(%arg0: tensor<4x8xf32>, %arg1: tensor<8x4xf32>) -> tensor<4x4xf32> {
  // === 1. 基础Linalg 操作 (触发 isMpuOp = true) ===
  // 遍历顺序： tensor.empty -> linalg.matmul
  // while 会跳过 tensor.empty， prevOp 停在 %0. 由于 %0 尚无 group_id， 进入else分支 ++groudID
  // 预期： group_id = 1
  %empty0 = tensor.empty() : tensor<4x4xf32>
  %0 = linalg.matmul ins(%arg0, %arg1 : tensor<4x8xf32>, tensor<8x4xf32>) 
                     outs(%empty0 : tensor<4x4xf32>) -> tensor<4x4xf32>
  
  // === 2. Arith 操作 (isMapuOp = false， 且呗while跳过) ===
  // while 发现 ！isMpuOp 为 true， 且匹配 start_with("arith")， 继续向前找 prevOp
  %c1 = arith.constant 1 : i32

  // === 3. ExtractSlice （触发 isMpuOp = true） ===
  // 条件检查：无 encoding，√ 无 droppedDims √， 单 Uses 且为 InsertSliceOp √
  // while 实际遍历： %1 -> 跳过 %c1（arith） -> 停在%0（matmul）
  // prevOp 指向 %0， isMpu（%0） = true 且又 group_id=1, 满足继承条件
  // 预期： group_id = 1(继承)
  %1 = tensor.extract_slice %0[0, 0] [2, 2] [1, 1] : tensor<4x4xf32> to tensor<2x2xf32>
  %2 = tensor.insert_slice %1 into %0[0, 0] [2, 2] [1, 1] : tensor<2x2xf32> into tensor<4x4xf32>

  // === 4. Transpose （isMpuOp = false, 且不在while跳过列表中） ===
  // while 检查 !isMpuOp(transpose) 为true，且不匹配arith/empty/expand， 直接break
  // prevOp停留在 %3. isMpuOp(prevOp)为false， 进入 else分支 ++groudId
  // 预期： 阻断继承链，准备开启新组
  %3 = linalg.transpose
    ins(%2 : tensor<4x4xf32>)
    outs(%0 : tensor<4x4xf32>)
    permutation = [1, 0]

  // === 5. Generic Op （触发 isMpuOp = true）===
  // prevOp 为 %3 （linalg.transpose）, isMpuOp 为 false
  // 进入 else: ++groudId （变为2）
  // 预期： group_id = 2
  %empty1 = tensor.empty() : tensor<4x4xf32>
  %generic = linalg.generic {library_call = "linalg_sort", indexing_maps = [#map, #map], iterator_types = ["parallel", "parallel"]}
    ins(%3 : tensor<4x4xf32>)
    outs(%empty1 : tensor<4x4xf32>)
    {
      ^bb0(%arg2: f32, %arg3: f32):
        %c2 = arith.addf %arg2, %arg3 : f32
        linalg.yield %c2 : f32
    } -> tensor<4x4xf32>
  
  return %generic : tensor<4x4xf32>
}